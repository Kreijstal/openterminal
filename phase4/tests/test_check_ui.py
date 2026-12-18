import importlib.util
from pathlib import Path
import unittest
from unittest.mock import Mock, patch
import tempfile
import json

script = Path(__file__).resolve().parents[1] / 'scripts/check_ui.py'
spec = importlib.util.spec_from_file_location('check_ui', script)
gate = importlib.util.module_from_spec(spec)
spec.loader.exec_module(gate)
capture_spec = importlib.util.spec_from_file_location('capture_ui', script.with_name('capture_ui.py'))
capture = importlib.util.module_from_spec(capture_spec)
capture_spec.loader.exec_module(capture)
layout_spec = importlib.util.spec_from_file_location('check_tab_layout', script.with_name('check_tab_layout.py'))
layout = importlib.util.module_from_spec(layout_spec)
layout_spec.loader.exec_module(layout)


class PrepareDesktopTest(unittest.TestCase):
    def test_tab_layout_uses_fresh_settings(self):
        with tempfile.TemporaryDirectory() as tmp:
            exe = Path(tmp) / 'original/WindowsTerminal.exe'
            settings = exe.parent / 'settings/settings.json'
            settings.parent.mkdir(parents=True)
            settings.write_text('{"tabWidthMode":"equal","other":true}')
            exe.touch()

            def inspect(copy, out, microsoft, extra, scenario, mode):
                self.assertEqual((scenario, mode), ('tab-layout', 'compact'))
                self.assertTrue((copy.parent / '.portable').is_file())
                data = json.loads((copy.parent / 'settings/settings.json').read_text())
                self.assertEqual(data, {'tabWidthMode': 'compact'})

            with patch.object(capture, 'launch', side_effect=inspect) as launch:
                capture.portable_capture(exe, Path(tmp) / 'results', 'tab-layout', False, 'compact')
            launch.assert_called_once()
            self.assertEqual(json.loads(settings.read_text()), {'tabWidthMode': 'equal', 'other': True})

    @patch.object(capture.time, 'sleep')
    def test_win_up_only_runs_for_restored_window(self, _):
        shortcut = Mock()
        capture.maximize(lambda: True, shortcut)
        shortcut.assert_not_called()
        capture.maximize(Mock(side_effect=[False, False, True]), shortcut)
        shortcut.assert_called_once_with()

    @patch.object(capture.time, 'sleep')
    def test_win_up_retries_once_and_stops_before_input(self, _):
        shortcut = Mock()
        capture.maximize(lambda: shortcut.call_count == 2, shortcut)
        self.assertEqual(shortcut.call_count, 2)
        shortcut.reset_mock()
        with self.assertRaisesRegex(RuntimeError, 'did not maximize'):
            capture.maximize(lambda: False, shortcut)
        self.assertEqual(shortcut.call_count, 2)


class TabLayoutTest(unittest.TestCase):
    def test_layout_requires_matching_geometry_and_complete_samples(self):
        samples = []
        for n in (1, 2, 3):
            x = 70 + 100 * n
            samples.append(dict(dpi=96, windows=[
                dict(rect=[0, 0, 1280, 800]),
                dict(window_class='DRAG_BAR_WINDOW_CLASS', visible=True, rect=[x, 0, 1100-x, 32])],
                tabs=[dict(selected=i == n-1, rect=[100*i, 0, 108 if i == n-1 else 100, 32])
                      for i in range(n)]))
        with tempfile.TemporaryDirectory() as tmp, patch('builtins.print'):
            root = Path(tmp)
            for mode in layout.MODES:
                for app in ('ms', 'open'):
                    path = root / f'{app}-{mode}' / 'capture.json'
                    path.parent.mkdir()
                    record = dict(sha256=app, xaml_sha256=app, scenario='tab-layout', microsoft=app == 'ms',
                                  measurements=dict(tabWidthMode=mode, samples=samples))
                    path.write_text(json.dumps(record))
            self.assertEqual(layout.geometry(record, mode, False)[-1], [100, 100])
            self.assertEqual(layout.compare(root), 0)
            samples[-1]['tabs'][0]['rect'][0] += 1
            path.write_text(json.dumps(record))
            self.assertEqual(layout.compare(root), 1)
            samples.pop()
            path.write_text(json.dumps(record))
            with self.assertRaisesRegex(ValueError, 'one, two and three'):
                layout.compare(root)


class UiGateTest(unittest.TestCase):
    def test_focus_must_move_between_terminal_controls_and_return(self):
        samples = [dict(tab_item_count=2, selected_indices=[i], focus_id=[42, 900, i],
                        role='ControlType.Text TermControl') for i in (1, 0, 1)]
        markers = ['echo second', 'echo first', 'echo second']

        def result(data, frames=markers):
            observed = gate.measure_focus(data, frames)
            return next(row[3] for row in gate.contracts({'UI-24': observed}) if row[0] == 24)

        self.assertTrue(result(samples))
        for change in (dict(focus_id=samples[0]['focus_id']), dict(focus_id=None),
                       dict(role='ControlType.Document '), dict(selected_indices=[1]),
                       dict(tab_item_count=1)):
            self.assertFalse(result([samples[0], dict(samples[1], **change), samples[2]]))
        self.assertFalse(result([*samples[:2], dict(samples[2], focus_id=[42, 900, 2])]))
        self.assertFalse(result(samples, ['echo second'] * 3))
        self.assertIsNone(result(samples, ['echo second', '', 'echo second']))

    def test_captures_require_matching_runtime(self):
        old = dict(sha256='exe')
        new = dict(old, xaml_sha256='runtime')
        self.assertTrue(gate.same_build(old, old))
        self.assertTrue(gate.same_build(new, new))
        self.assertFalse(gate.same_build(old, new))
        self.assertFalse(gate.same_build(new, dict(new, xaml_sha256='other')))

    def test_duplicate_build_cannot_demonstrate_mutation(self):
        meta = dict(sha256='host', xaml_sha256='runtime', microsoft=False)
        with tempfile.TemporaryDirectory() as tmp:
            directory = Path(tmp)
            (directory / 'capture.json').write_text(json.dumps(meta))
            with self.assertRaisesRegex(ValueError, 'distinct mutant'):
                gate.measure_mutation(directory, meta, True)

    def test_scenario_rejects_another_runtime(self):
        meta = dict(sha256='host', xaml_sha256='runtime', microsoft=False)
        with tempfile.TemporaryDirectory() as tmp:
            directory = Path(tmp)
            (directory / 'capture.json').write_text(json.dumps(dict(meta, xaml_sha256='other')))
            with self.assertRaisesRegex(ValueError, 'different build'):
                gate.measure_scenario(directory, meta)

    def test_profile_requires_persisted_name_and_reopened_sidebar(self):
        meta = dict(sha256='host', xaml_sha256='runtime', microsoft=False)
        with tempfile.TemporaryDirectory() as tmp:
            directory = Path(tmp)
            frames = ['settings', 'reopened']
            for name in frames:
                gate.Image.new('L', (1280, 710)).save(directory / (name + '.png'))
            def result(names, sidebar):
                record = dict(meta, scenario='profile', frames=frames,
                              measurements=dict(count_delta=len(names), created_names=names))
                (directory / 'capture.json').write_text(json.dumps(record))
                with patch.object(gate, 'ocr', side_effect=['add a new profile', sidebar]):
                    data = gate.measure_scenario(directory, meta)
                return next(row[3] for row in gate.contracts(data) if row[0] == 22)
            self.assertTrue(result(['Trial'], 'trial add a new profile'))
            self.assertIs(result(['Profile 4'], 'trial add a new profile'), False)
            self.assertIs(result(['Trial'], 'add a new profile'), False)
            self.assertIs(result([], 'trial add a new profile'), False)
            self.assertIsNone(result(['Trial'], ''))

    def test_dpi_requires_two_real_scales_and_receiving_tab(self):
        meta = dict(sha256='host', xaml_sha256='runtime', microsoft=False)
        with tempfile.TemporaryDirectory() as tmp:
            directory = Path(tmp)
            frames = ['beforeMove', 'afterMove', 'afterClick', 'firstAgain', 'secondAgain']
            for name in frames:
                size = (1280, 710) if name == 'beforeMove' else (1920, 1120)
                image = gate.Image.new('L', size, 12)
                image.paste(46, (0, 0, size[0], 32 if name == 'beforeMove' else 48))
                image.save(directory / (name + '.png'))

            def result(first='echo first', second='echo second echo target', dpi=144):
                data = dict(dpi=[96, dpi], bounds=[1272, -8, 3208, 1136])
                record = dict(meta, scenario='dpi', frames=frames, measurements=data)
                (directory / 'capture.json').write_text(json.dumps(record))
                moved = 'powershell powershell powershell 5.1 microsoft corporation echo first'
                with patch.object(gate, 'ocr', side_effect=[
                        'echo first', moved, 'echo second echo target', first, second]):
                    fields = gate.measure_scenario(directory, meta)
                return next(row[3] for row in gate.contracts(fields) if row[0] == 28)

            self.assertTrue(result())
            self.assertFalse(result(first='echo first echo target'))
            self.assertIsNone(result(second='echo second'))
            with self.assertRaises(ValueError):
                result(dpi=96)
            stale = gate.Image.new('L', (1920, 1120), 12)
            stale.paste(46, (0, 0, 1920, 32))
            stale.save(directory / 'afterMove.png')
            self.assertFalse(result())

    def test_tab_targets_require_the_correct_shell_and_only_one_survivor(self):
        first = 'powershell echo first'
        second = 'powershell echo second'
        remaining = 'windows powershell powershell 5.1 echo second echo alive'

        def results(icon=first + ' echo icon', padding=first + ' echo padding',
                    survivor=remaining, selected=second):
            with patch.object(gate, 'ocr', side_effect=[
                    first, second, survivor, icon, padding, selected, second]):
                return gate.tab_interactions('tab-targets', lambda _: gate.Image.new('L', (1, 1)), {})

        self.assertTrue(all(results().values()))
        self.assertFalse(results(icon=second + ' echo icon')['icon'])
        self.assertFalse(results(padding=second + ' echo padding')['padding'])
        self.assertIsNone(results(selected=first)['padding'])
        self.assertFalse(results(survivor=remaining + ' windows powershell')['close-button'])
        self.assertFalse(results(survivor=first + ' echo alive')['close-button'])

    def test_middle_close_has_to_leave_the_other_shell_alive(self):
        first, second = 'echo first', 'echo second'
        one = 'windows powershell powershell 5.1 echo second echo alive'

        def result(remaining):
            with patch.object(gate, 'ocr', side_effect=[first, second, remaining]):
                return gate.tab_interactions('middle-close', lambda _: gate.Image.new('L', (1, 1)),
                                             {})['middle-close']

        self.assertTrue(result(one))
        self.assertFalse(result(one + ' windows powershell'))
        self.assertFalse(result(one.replace('second', 'first')))
        self.assertFalse(result(one.replace('alive', 'dead')))

    def test_middle_away_keeps_both_tabs_until_release(self):
        both = 'windows powershell windows powershell powershell 5.1 echo second'
        one = 'windows powershell powershell 5.1 echo second echo alive'

        def result(pressed=both, outside=both, remaining=one):
            with patch.object(gate, 'ocr', side_effect=['echo first', both, remaining, pressed, outside]):
                return gate.tab_interactions('middle-away', lambda _: gate.Image.new('L', (1, 1)),
                                             {})['middle-away']

        self.assertTrue(result())
        self.assertFalse(result(pressed=one))
        self.assertFalse(result(outside=one))
        self.assertFalse(result(remaining=both + ' echo alive'))

    def test_close_all_needs_a_prompt_and_a_normal_exit(self):
        def result(status, prompt='close all tabs cancel'):
            with patch.object(gate, 'ocr', side_effect=['echo first', 'echo second', prompt]):
                return gate.tab_interactions('close-all', lambda _: gate.Image.new('L', (1, 1)),
                                             {'exit_code': status})['close-all']

        self.assertTrue(result(0))
        self.assertFalse(result(0, prompt='no prompt'))
        self.assertFalse(result(None))
        self.assertFalse(result(0xc0000005))

    def test_keybinding_requires_conflict_and_independent_shell_markers(self):
        meta = dict(sha256='host', xaml_sha256='runtime', microsoft=False)
        with tempfile.TemporaryDirectory() as tmp:
            directory = Path(tmp)
            frames = ['proposed', 'conflict', 'dismissed', 'original', 'shortcut', 'firstAgain']
            for name in frames:
                gate.Image.new('L', (1280, 710)).save(directory / (name + '.png'))
            record = dict(meta, scenario='keybinding', frames=frames, measurements={})

            def result(preview='ctrl+shift+t', shortcut='echo second', dismissed='',
                       choice='cancel', microsoft=False):
                record['microsoft'] = microsoft
                (directory / 'capture.json').write_text(json.dumps(record))
                with patch.object(gate, 'ocr', side_effect=[
                        preview, 'already new tab overwrite ' + choice, dismissed,
                        'echo first', shortcut, 'echo first']):
                    fields = gate.measure_scenario(directory, dict(meta, microsoft=microsoft))
                return next(row[3] for row in gate.contracts(fields) if row[0] == 23)

            self.assertTrue(result())
            self.assertFalse(result(preview=''))
            self.assertFalse(result(shortcut='echo first echo second'))
            self.assertFalse(result(dismissed='overwrite'))
            self.assertTrue(result(choice='yes', microsoft=True))
            self.assertFalse(result(choice='', microsoft=True))
            self.assertFalse(result(choice='yes', microsoft=True, dismissed='overwrite'))

    def test_theme_requires_resources_readable_controls_and_persistence(self):
        meta = dict(sha256='host', xaml_sha256='runtime', microsoft=False)
        with tempfile.TemporaryDirectory() as tmp:
            directory = Path(tmp)
            dark = gate.Image.new('L', (1280, 710), 40)
            dark.save(directory / 'dark.png')

            def result(background=249, card=255, saved='light', sidebar='appearance'):
                light = gate.Image.new('L', dark.size, background)
                light.paste(card, (250, 32, 955, 710))
                light.save(directory / 'light.png')
                record = dict(meta, scenario='theme', frames=['dark', 'light'],
                              measurements=dict(saved_theme=saved))
                (directory / 'capture.json').write_text(json.dumps(record))
                with patch.object(gate, 'ocr', side_effect=[
                        'application theme', 'appearance', 'dark',
                        'application theme', sidebar, 'light']):
                    data = gate.measure_scenario(directory, meta)
                return next(row[3] for row in gate.contracts(data) if row[0] == 27)

            self.assertTrue(result())
            self.assertFalse(result(background=255))
            self.assertFalse(result(card=45))
            self.assertFalse(result(saved='dark'))
            self.assertFalse(result(sidebar=''))

    def test_scratchpad_requires_new_text_and_unchanged_shell(self):
        meta = dict(sha256='host', xaml_sha256='runtime', microsoft=False)
        with tempfile.TemporaryDirectory() as tmp:
            directory = Path(tmp)
            frames = ['scratchpad', 'scratchpadText']
            for name in frames:
                gate.Image.new('L', (1280, 710)).save(directory / (name + '.png'))
            record = dict(meta, scenario='scratchpad', frames=frames, measurements={})
            (directory / 'capture.json').write_text(json.dumps(record))
            def result(editor, shell, before):
                with patch.object(gate, 'ocr', side_effect=['echo first', editor, shell, before]):
                    data = gate.measure_scenario(directory, meta)
                return next(row[3] for row in gate.contracts(data) if row[0] == 26)
            self.assertTrue(result('alpha', 'echo first', ''))
            self.assertIs(result('alpha', 'echo first alpha', ''), False)
            self.assertIsNone(result('alpha', 'echo first', 'alpha'))
            self.assertIsNone(result('', 'echo first', ''))

    def test_inventory(self):
        self.assertEqual(set(gate.inventory()), {f'UI-{i:02}' for i in range(1, 31)})

    def test_never_pass_missing_or_blocked(self):
        rows = [(1, 'pass', 'a', True), (1, 'blocked', 'b', None)]
        result = gate.summarize(rows, gate.inventory())
        self.assertEqual(result['coverage']['untested'], 30)
        self.assertEqual(result['totals'], {'red': 0, 'green': 1, 'untested': 1})

    def test_one_failure_keeps_group_red(self):
        rows = [(1, 'fail', 'a', False), (1, 'pass', 'b', True)]
        result = gate.summarize(rows, gate.inventory())
        self.assertEqual(result['items']['UI-01']['status'], 'red')
        self.assertEqual(result['coverage']['untested'], 29)

    def test_failed_dialog_blocks_escape(self):
        from collections import defaultdict
        frames = defaultdict(str, start='echo first', plus='echo second', cancel='echo second')
        results = {frame: value for _, _, frame, value in gate.evaluate(frames, True)}
        self.assertFalse(results['dialog'])
        self.assertIsNone(results['cancel'])
        self.assertIsNone(results['target'])

    def test_switcher_requires_both_rows(self):
        from collections import defaultdict
        frames = defaultdict(str, start='echo first', plus='echo second')
        for count in range(3):
            frames['switcher'] = 'windows powershell ' * count
            actual = next(value for _, _, frame, value in gate.evaluate(frames, True)
                          if frame == 'switcher')
            self.assertEqual(actual, count == 2)

    def test_contract_observations(self):
        def status(fields):
            return next(row[3] for row in gate.contracts({'UI-15': fields}) if row[0] == 15)
        self.assertIsNone(status({}))
        self.assertIsNone(status({'warning_visible': True}))
        self.assertIs(status({'warning_visible': False}), False)
        self.assertIs(status({'warning_visible': True, 'characters_sent': 0}), True)
        self.assertIs(status({'warning_visible': True, 'characters_sent': False}), False)

    def test_full_plan_maps_every_item(self):
        from collections import defaultdict
        frames = defaultdict(str, contrast=False)
        rows = [*gate.evaluate(frames, False), *gate.extra_checks(frames),
                *gate.extended_checks({}), *gate.contracts({})]
        self.assertEqual({f'UI-{n:02}' for n, *_ in rows}, set(gate.inventory()))
        self.assertEqual(len(rows), 46)
        self.assertEqual(len({name for _, name, _, _ in rows}), 46)

    def test_strict_missing_scenarios_cannot_pass(self):
        results = list(gate.extended_checks({'icon': True, 'padding': False}))
        self.assertEqual(len(results), 8)
        self.assertEqual(sum(status is None for *_, status in results), 6)
        self.assertEqual(gate.summarize(results, gate.inventory())['totals'],
                         {'red': 1, 'green': 1, 'untested': 6})
