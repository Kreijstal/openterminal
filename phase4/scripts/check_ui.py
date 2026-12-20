"""Run behavioral assertions on capture_ui.py frames and report checklist coverage."""
import argparse
from collections import Counter
import io
import json
import os
from pathlib import Path
import re
import subprocess

from PIL import Image, ImageChops, ImageOps, ImageStat

TODO = Path(__file__).resolve().parents[1] / 'UI-TODO.md'


def inventory():
    rows = re.findall(r'^- \[.\] (UI-\d+) \*\*\w+ · (.+?)\.\*\*', TODO.read_text(encoding='utf8'), re.M)
    if not rows or len(dict(rows)) != len(rows):
        raise ValueError('Missing or duplicate test IDs')
    return dict(rows)


def ocr(im, psm="11"):
    stream = io.BytesIO()
    ImageOps.invert(im.convert('L').resize((round(im.width*1.8), round(im.height*1.8)))).save(stream, 'PNG')
    result = subprocess.run(['tesseract', 'stdin', 'stdout', '--psm', psm], input=stream.getvalue(),
                            stdout=subprocess.PIPE, stderr=subprocess.PIPE, env=dict(os.environ, OMP_THREAD_LIMIT='1'),
                            timeout=20, check=True)
    return ' '.join(result.stdout.decode().lower().split())


def same_build(a, b):
    # Older captures have only the executable hash. Never pair an old
    # capture with a new one whose XAML implementation can be identified.
    return a['sha256'] == b['sha256'] and a.get('xaml_sha256') == b.get('xaml_sha256')


def dialog_text(im):
    text = ocr(im)
    if 'close all tabs' in text and 'cancel' not in text:
        # Thin focus outlines can merge with the button text in sparse
        # layout detection. Remove midtones, keeping the bright glyphs.
        text += ' ' + ocr(im.convert('L').point(lambda x: 255 if x > 151 else 0))
    return text


def evaluate(t, dark_menu):
    """Probe one observable outcome per assertion. None means a missing prerequisite."""
    two = 'echo first' in t['start'] and 'echo second' in t['plus']
    split = t['split'].count('powershell 5.1') == 2
    dialog = 'close all tabs' in t['dialog'] and 'cancel' in t['dialog']
    menu = 'command prompt' in t['menu'] and 'settings' in t['menu']
    cmd = 'microsoft windows [version' in t['cmd']
    yield 29, 'Launch and echo first', 'start', 'echo first' in t['start']
    yield 29, 'Plus opens an independent shell', 'plus', two and 'echo first' not in t['plus']
    if 'contrast' in t:
        yield 10, 'Tab background follows keyboard selection', 'number', (
            t['contrast'] if two and 'echo first' in t['number'] else None)
    yield 1, 'Click first tab restores first marker', 'click', 'echo first' in t['click'] if two else None
    yield 29, 'Ctrl+Alt+1 shows first marker', 'number', 'echo first' in t['number'] if two else None
    yield 3, 'Ctrl+Tab displays switcher', 'switcher', t['switcher'].count('windows powershell') >= 2 if two else None
    yield 3, 'Releasing Ctrl activates second tab', 'cycle', 'echo second' in t['cycle'] if two else None
    yield 9, 'Right-click offers Rename tab', 'context', 'rename tab' in t['context'] if two else None
    yield 29, 'Profile menu offers CMD and settings', 'menu', menu
    yield 13, 'Dark menu background', 'menu', dark_menu if menu else None
    yield 29, 'Ctrl+Shift+2 launches CMD', 'cmd', cmd
    yield 29, 'Ctrl+Shift+W returns to second shell', 'back', 'echo second' in t['back'] if cmd else None
    yield 5, 'Close-all question and Cancel visible', 'dialog', dialog if two else None
    yield 4, 'Escape dismisses confirmation and returns to shell', 'cancel', (
        'close all tabs' not in t['cancel'] and 'echo second' in t['cancel'] if dialog else None)
    yield 16, 'Split renders two shell banners', 'split', split
    yield 7, 'Split does not type D', 'split', (
        not re.search(r'>\s*d\b', t['split']) if split and t['split'].count('>') >= 2 else None)
    yield 6, 'Right pane receives echo right', 'target', 'echo right' in t['right'] if split else None
    yield 8, 'Closing a pane leaves one shell', 'teardown', (
        t['teardown'].count('powershell 5.1') == 1 and 'echo second' in t['teardown'] if split else None)


def extra_checks(t):
    yield 18, 'Ctrl+Shift+F shows Find', 'find', 'find' in t['find']
    yield 14, 'Command palette offers Clear buffer', 'palette', 'clear buffer' in t['palette']
    fresh = t['newtab'].count('powershell') >= 3 and 'echo first' not in t['newtab']
    yield 29, 'Ctrl+Shift+T opens a fresh shell', 'newtab', fresh
    yield 2, 'Removing active tab restores previous shell', 'closed', (
        'echo first' in t['closed'] and t['closed'].count('powershell') == 2 if fresh else None)
    settings = 'default profile' in t['settings']
    yield 20, 'Ctrl+comma opens settings', 'settings', settings
    yield 21, 'Startup shows language and IME options', 'settings', (
        'language' in t['settings'] and 'ime input mode' in t['settings'] if settings else None)
    yield 20, 'Settings navigation includes Interaction', 'settings', (
        'interaction' in t['settings'] if settings else None)


# Supplementary interactions share a UI group with the core checks.
EXTRA_CHECKS = {
    'palette': (14, 'Filter and execute Duplicate tab with Enter', 'executed'),
    'palette-click': (14, 'Filter and execute Duplicate tab with click', 'executed'),
    'icon': (1, 'Click the inactive icon and type into that shell', 'icon'),
    'padding': (1, 'Click inactive tab padding and type into that shell', 'padding'),
    'close-button': (2, 'Close inactive tab with its close button', 'remaining'),
    'middle-away': (11, 'Middle button keeps both tabs until release over the shell', 'remaining'),
    'middle-close': (11, 'Middle click closes only the inactive tab', 'remaining'),
    'close-all': (5, 'Close all confirms and exits normally', 'confirm'),
}


def extended_checks(measured):
    # The denominator must not shrink when a capture directory is missing.
    for name, check in EXTRA_CHECKS.items():
        yield *check, measured.get(name)


def tab_interactions(scenario, frame, data):
    def shell(name):
        return ocr(frame(name).crop((0, 0, 900, 440)))

    def second_only(text):
        return 'echo second' in text and 'echo first' not in text

    if 'echo first' not in shell('start') or not second_only(shell('second')):
        raise ValueError('Two independent shells are required')
    if scenario == 'close-all':
        prompt = dialog_text(frame('confirm'))
        return {'close-all': 'close all tabs' in prompt and 'cancel' in prompt and
                type(data.get('exit_code')) is int and data['exit_code'] == 0}
    remaining = shell('remaining')
    survivor = (second_only(remaining) and 'echo alive' in remaining and
                remaining.count('powershell') == 2)
    if scenario == 'middle-close':
        return {'middle-close': survivor}
    if scenario == 'middle-away':
        pressed, outside = shell('pressed'), shell('outside')
        held = all(second_only(text) and text.count('powershell') >= 3 for text in (pressed, outside))
        return {'middle-away': held and survivor}
    icon, padding = shell('icon'), shell('padding')
    second, before = shell('secondAgain'), shell('beforeClose')
    return {
        'icon': ('echo icon' in icon and 'echo first' in icon and 'echo second' not in icon and
                 second_only(second) and 'echo icon' not in second),
        'padding': ('echo padding' in padding and 'echo first' in padding and 'echo second' not in padding and
                    second_only(before) and 'echo padding' not in before) if second_only(second) else None,
        'close-button': survivor if second_only(before) else None,
    }


def measure_scenario(directory, meta):
    record = json.loads((directory / 'capture.json').read_text())
    if not same_build(record, meta) or record['microsoft'] != meta['microsoft']:
        raise ValueError('Scenario from a different build')
    scenario = record['scenario']
    data = record['measurements']

    def frame(name):
        if name not in record['frames']:
            raise ValueError(f'Incomplete {scenario} capture, missing {name}')
        with Image.open(directory / (name + '.png')) as im:
            secondary = scenario == 'dpi' and name not in ('start', 'beforeMove')
            if im.size != ((1920, 1120) if secondary else (1280, 710)):
                raise ValueError('Wrong capture geometry')
            return im.convert('L')

    if scenario in ('tab-targets', 'close-all', 'middle-close', 'middle-away'):
        return {'extra': tab_interactions(scenario, frame, data)}
    if scenario == 'dpi':
        if data['dpi'] != [96, 144] or data['bounds'][0] < 1200:
            raise ValueError('Expected a real move from the 96 DPI to the 144 DPI monitor')
        def shell(name):
            return ocr(frame(name).crop((0, 0, 1080, 430)))
        if 'echo first' not in shell('beforeMove'):
            raise ValueError('First tab must be active before the move')
        moved, clicked = shell('afterMove'), shell('afterClick')
        first, second = shell('firstAgain'), shell('secondAgain')
        # Both headers and the full banner, prompt and marker must survive
        # the move. Check both tabs again, independent of the pointer.
        intact = (moved.count('powershell') >= 3 and 'echo first' in moved and
                  'powershell 5.1' in moved and 'microsoft corporation' in moved and
                  'echo first' in first and 'echo second' in second)
        # Measure the strip on an empty part of the title bar, well away
        # from labels and caption buttons. A correctly routed click alone
        # also worked with a stale 96 DPI layout on the second display.
        def strip_height(name):
            strip = frame(name).crop((840, 0, 1020, 72)).resize((1, 72))
            background = strip.getpixel((0, 70))
            return next((y for y in range(12, 72)
                         if abs(strip.getpixel((0, y)) - background) < 8), 72)
        before, after = strip_height('beforeMove'), strip_height('afterMove')
        fields = {'content_clipped': not intact,
                  'tab_strip_scaled': 28 <= before <= 36 and abs(after - 1.5 * before) <= 2}
        if 'echo target' in first:
            fields['receiving_shell_index'] = 0
        elif ('echo second' in clicked and 'echo target' in clicked and
              'echo target' in second and 'echo first' in first):
            fields['receiving_shell_index'] = 1
        return {'UI-28': fields}
    # Prior OpenXAML captures used the old, narrow Settings pane.
    expanded = record['microsoft'] or data.get('settings_pane') == 320
    if scenario == 'keybinding':
        # Microsoft uses a flyout with Yes and outside dismissal. The
        # OpenXAML dialog also presents an explicit Cancel button.
        binding = (388, 225, 484, 261) if record['microsoft'] else (332, 218, 590, 258) if expanded else (248, 174, 520, 213)
        question = (321, 100, 774, 219) if record['microsoft'] else (400, 263, 880, 489)
        preview = ocr(frame('proposed').crop(binding), '7')
        conflict = ocr(frame('conflict').crop(question))
        dismissed = ocr(frame('dismissed').crop(question), '6')
        original = ocr(frame('original').crop((0, 0, 760, 340)))
        shortcut = ocr(frame('shortcut').crop((0, 0, 760, 340)))
        again = ocr(frame('firstAgain').crop((0, 0, 760, 340)))
        shown = ('ctrl+shift+t' in preview.replace(' ', '') and 'already' in conflict and
                 'new tab' in conflict and 'overwrite' in conflict and
                 ('yes' if record['microsoft'] else 'cancel') in conflict)
        preserved = ('overwrite' not in dismissed and 'echo first' in original and
                     'echo second' in shortcut and 'echo first' not in shortcut and
                     'echo first' in again and 'echo second' not in again)
        return {'UI-23': {'conflict_shown': shown, 'cancel_preserves_binding': preserved}}
    if scenario == 'theme':
        # The non-Mica SettingsPageBackground variants come from MainPage.xaml.
        # Check the resource on an unobstructed patch and the foreground on
        # two different surfaces. The selected combo also has to be bound.
        dark, light = frame('dark'), frame('light')
        def median(im, box):
            return ImageStat.Stat(im.crop(box)).median[0]

        def labels(im):
            if expanded:
                return (ocr(im.crop((340, 86, 554, 130)), '7'),
                        ocr(im.crop((38, 202, 182, 244)), '7'),
                        ocr(im.crop((1015, 90, 1087, 126)), '7'))
            return (ocr(im.crop((260, 38, 435, 72)), '7'),
                    ocr(im.crop((14, 122, 176, 156)), '7'),
                    ocr(im.crop((821, 43, 865, 76)), '7'))

        first = labels(dark)
        if 'application theme' not in first[0] or 'appearance' not in first[1] or 'dark' not in first[2]:
            raise ValueError('Expected dark Appearance settings before switching theme')
        second = labels(light)
        page = (321, 192, 333, 565) if expanded else (1030, 250, 1240, 520)
        card = (590, 85, 860, 126) if expanded else (480, 40, 750, 79)
        variants = (median(dark, page), median(light, page))
        visible = ('application theme' in second[0] and 'appearance' in second[1] and
                   'light' in second[2] and median(dark, card) < 80 and median(light, card) > 205)
        return {'UI-27': {'preview_updated': visible and data['saved_theme'] == 'light',
                          'unresolved_theme_keys': [] if variants == (40, 249)
                          else ['SettingsPageBackground']}}
    if scenario == 'profile':
        sidebar = (42, 448, 310, 695) if expanded else (8, 448, 235, 695)
        initial = ocr(frame('settings').crop(sidebar), '6')
        if 'add a new profile' not in initial or 'trial' in initial:
            raise ValueError('Invalid starting profile list')
        reopened = ocr(frame('reopened').crop(sidebar), '6')
        fields = {'profile_count_delta': data['count_delta']}
        names = data['created_names']
        if len(names) == 1:
            if names[0] != 'Trial' or 'trial' in reopened:
                fields['profile_name'] = names[0]
            elif 'add a new profile' in reopened:
                fields['profile_name'] = None
        return {'UI-22': fields}
    if scenario == 'scratchpad':
        before, after = frame('scratchpad'), frame('scratchpadText')
        prompt = (0, 34, 628, 280)
        if 'echo first' not in ocr(before.crop(prompt)):
            raise ValueError('Missing shell marker in scratchpad capture')
        editor = (650, 35, 1010, 690)
        text = ocr(after.crop(editor), '6')
        fields = {}
        # A visible marker in the shell is a failure even if also in the editor.
        if 'alpha' in ocr(after.crop(prompt)):
            fields['shell_received_text'] = True
        else:
            change = ImageChops.difference(before.crop(prompt), after.crop(prompt)).getbbox()
            if change is None or (change[2] - change[0] <= 2 and change[3] - change[1] <= 20):
                fields['shell_received_text'] = False
        if text == 'alpha' and 'alpha' not in ocr(before.crop(editor), '6'):
            fields['scratchpad_text'] = 'Alpha'
        return {'UI-26': fields}
    if scenario == 'accessibility':
        samples = data.get('focus_samples')
        if not samples or len(samples) != 3:
            return {'UI-24': {}}
        markers = [ocr(frame(name).crop((0, 0, 840, 320)))
                   for name in ('twoTabs', 'firstAgain', 'secondAgain')]
        return {'UI-24': measure_focus(samples, markers)}
    if scenario == 'windows':
        before, after = data['initial_bounds'], data['restored_bounds']
        screen = data['fullscreen_bounds']
        # A shell banner at the very top is positive evidence of hidden chrome.
        top = (0, 0, 600, 42)
        title_hidden = (screen == [0, 0, 1280, 800] and
                        'powershell 5.1' in ocr(frame('fullscreen').crop(top), '6') and
                        'powershell 5.1' not in ocr(frame('restored').crop(top), '6'))
        window = dict(window_count_sequence=data['windows'])
        if 'originalWindow' in record['frames']:
            prompt = ocr(frame('originalWindow'))
            window['original_shell_alive'] = 'echo first' in prompt and 'echo alive' in prompt
        return {'UI-19': dict(titlebar_hidden_in_fullscreen=title_hidden,
                              original_bounds_restored=before == after and before != screen),
                'UI-25': window}
    if scenario == 'clipboard':
        warning = ocr(frame('warning').crop((403, 180, 885, 600)), '6')
        visible = 'multiple lines' in warning and 'paste anyway' in warning and 'cancel' in warning
        paste = dict(warning_visible=visible)
        # Ignore the blinking caret. The entire rest of the prompt and
        # scrollback must be unchanged. An ambiguous image stays unmeasured.
        before, after = frame('start'), frame('afterCancel')
        change = ImageChops.difference(before, after).getbbox()
        if change is None or (change[2] - change[0] <= 2 and change[3] - change[1] <= 20):
            paste['characters_sent'] = 0
        elif 'echo alpha' in ocr(after):
            # Report only the observed prefix if the second line was absent.
            paste['characters_sent'] = len('echo alpha\r\necho beta' if 'echo beta' in ocr(after)
                                           else 'echo alpha')
        return {'UI-15': paste, 'UI-17': dict(clipboard=data['copied']) if 'copied' in data else {}}
    def order(name):
        # Read each label independently of the adjacent icon and close glyph.
        header = frame(name)
        if not record['microsoft']:
            # Use a single layout for the entire frame. Archived builds used
            # 120-DIP tabs after the workspace button for these short names.
            for positions in ((43, 283), (59, 179)):
                labels = []
                for x in positions:
                    crop = header.crop((x-2, 3, x+53, 28))
                    title = ocr(crop.point(lambda v: 255 if v > 108 else 0), '7')
                    if title in ('alpha', 'beta'):
                        labels.append(title.title())
                if len(labels) == 2 or (name == 'remaining' and labels):
                    return labels
        full = header.crop((0, 0, 550, 31))
        titles = ocr(full.point(lambda v: 255 if v > 151 else 0), '6')
        return [label.title() for label in re.findall(r'alpha|beta|windows powershell', titles)]

    if scenario == 'drag':
        if order('beforeDrag') != ['Alpha', 'Beta']:
            return {'UI-12': {}}
        drag = {}
        labels = order('afterDrag')
        if len(labels) == 2:
            drag['tab_order'] = labels
        prompt = ocr(frame('active'))
        if 'echo target' in prompt:
            if ('echo first' in prompt) != ('echo second' in prompt):
                drag['active_shell'] = 'Alpha' if 'echo first' in prompt else 'Beta'
        return {'UI-12': drag}
    if scenario == 'tabs':
        duplicate = order('duplicate')
        remaining = order('remaining')
        tabs = {}
        if remaining:
            tabs['remaining_title'] = remaining[0]
        if len(duplicate) == 2 and remaining:
            tabs['remaining_tabs'] = len(remaining)
        return {'UI-11': tabs}
    if scenario in ('palette', 'palette-click'):
        row = frame('filtered').crop((271, 75, 1000, 150))
        filtered = ocr(row.point(lambda x: 255 if x > 151 else 0), '6')
        executed = ocr(frame('executed'))
        return {'extra': {scenario: 'duplicate tab' in filtered and
                          'duplicate tab' not in executed and 'echo first' not in executed and
                          'powershell 5.1' in executed}}
    raise ValueError('Unknown scenario ' + str(scenario))


def measure_focus(samples, markers):
    """Track shell identity independently of SelectionItem.IsSelected."""
    focus = [sample['focus_id'] for sample in samples]
    fields = dict(tab_counts=[s['tab_item_count'] for s in samples],
                  selected_indices=[s['selected_indices'] for s in samples],
                  terminal_focus=all(s['role'] == 'ControlType.Text TermControl' for s in samples),
                  focus_restored=all(focus) and focus[0] == focus[2] and focus[0] != focus[1])
    shells = []
    for text in markers:
        first, second = 'echo first' in text, 'echo second' in text
        if first == second:
            return fields
        shells.append(int(second))
    fields['visible_shells'] = shells
    return fields


def measure_mutation(directory, control, passed):
    """Use a separate build of the same host with tab activation removed."""
    mutant = json.loads((directory / 'capture.json').read_text())
    if (mutant['sha256'] != control['sha256'] or mutant['microsoft'] != control['microsoft'] or
            not mutant.get('xaml_sha256') or not control.get('xaml_sha256') or
            mutant['xaml_sha256'] == control['xaml_sha256']):
        raise ValueError('Expected the same executable with a distinct mutant XAML DLL')
    frames = {}
    for name in ('start', 'plus', 'click', 'number'):
        if name not in mutant['frames']:
            raise ValueError('Incomplete mutation capture')
        with Image.open(directory / (name + '.png')) as im:
            if im.size != (1280, 710):
                raise ValueError('Invalid mutation capture geometry')
            frames[name] = ocr(im)
    ready = ('echo first' in frames['start'] and 'echo second' in frames['plus'] and
             'echo first' in frames['number'])
    result = {}
    if passed is not None:
        result['control'] = 'green' if passed else 'red'
    if ready and ('echo first' in frames['click'] or 'echo second' in frames['click']):
        result['mutant'] = 'green' if 'echo first' in frames['click'] else 'red'
    return result, mutant['xaml_sha256']


def contracts(observed):
    definitions = json.loads((TODO.parent / 'ui-contracts.json').read_text(encoding='utf8'))
    if observed.keys() - definitions.keys():
        raise ValueError('Unknown observation ID')
    for key, (action, expected) in definitions.items():
        actual = observed.get(key, {})
        if not isinstance(actual, dict) or actual.keys() - expected.keys():
            raise ValueError('Invalid observation for ' + key)
        # Compare values and JSON types. A known mismatch wins over missing fields.
        mismatch = any(json.dumps(v) != json.dumps(expected[k]) for k, v in actual.items())
        result = False if mismatch else True if actual.keys() == expected.keys() else None
        yield int(key[3:]), action, 'observations', result


def summarize(rows, items):
    checks = []
    for number, name, frame, result in rows:
        key = f'UI-{number:02}'
        if key not in items:
            raise ValueError(key)
        checks.append(dict(id=key, test=name, frame=frame, status=(
            'untested' if result is None else 'green' if result else 'red')))
    totals = Counter(c['status'] for c in checks)
    states = {}
    for key, title in items.items():
        seen = {c['status'] for c in checks if c['id'] == key}
        state = 'red' if 'red' in seen else 'green' if seen == {'green'} else 'untested'
        states[key] = dict(title=title, status=state)
    coverage = Counter(i['status'] for i in states.values())
    for status in ('red', 'green', 'untested'):
        totals.setdefault(status, 0)
        coverage.setdefault(status, 0)
    return dict(checks=checks, totals=totals, items=states, coverage=coverage)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('capture', type=Path)
    parser.add_argument('--extra', type=Path, help='second capture from the same executable')
    parser.add_argument('--observations', type=Path, help='optional independent measurements keyed by UI ID')
    parser.add_argument('--scenario', type=Path, action='append', default=[],
                        help='optional capture_ui.py --scenario directory, may be repeated')
    parser.add_argument('--mutant', type=Path, help='core capture with tab activation removed')
    parser.add_argument('--json', type=Path)
    parser.add_argument('--strict', action='store_true', help='also fail on uncovered checklist items')
    args = parser.parse_args()
    meta = json.loads((args.capture / 'capture.json').read_text())
    text = {}
    tabs = {}
    for name in 'start plus click number switcher cycle context menu cmd back dialog cancel split target teardown'.split():
        if name not in meta['frames']:
            parser.error('incomplete run, missing ' + name)
        with Image.open(args.capture / (name + '.png')) as im:
            if im.size != (1280, 710):
                parser.error('wrong capture geometry')
            if name == 'switcher':
                # Count the two actual rows. Exclude tab headers and the shell
                # banner, and remove the selected row's background before OCR.
                panel = im.crop((270, 32, 1010, 161)).convert('L')
                text[name] = ocr(panel.point(lambda x: 255 if x > 151 else 0), '6')
            elif name == 'dialog':
                text[name] = dialog_text(im)
            else:
                text[name] = ocr(im)
            if name in ('plus', 'number'):
                tabs[name] = [ImageStat.Stat(im.convert('L').crop((x, 5, x+12, 24))).median[0]
                              for x in (75, 300)]
            if name == 'target':
                text['right'] = ocr(im.crop((650, 32, 1270, 440)))
            if name == 'menu':
                dark = ImageStat.Stat(im.convert('L').crop((520, 55, 705, 148))).median[0] < 128
    if 'powershell' not in text['start']:
        parser.error('invalid capture or unreadable PowerShell profile')
    # Both tab backgrounds must change in opposite directions, independent of theme polarity.
    a, b = [x-y for x, y in zip(tabs['plus'], tabs['number'])]
    text['contrast'] = a*b < 0 and min(abs(a), abs(b)) >= 10
    rows = list(evaluate(text, dark))
    if args.extra:
        extra = json.loads((args.extra / 'capture.json').read_text())
        if not same_build(extra, meta) or extra['microsoft'] != meta['microsoft']:
            parser.error('different builds in capture pair')
        for name in ('start', 'find', 'palette', 'newtab', 'closed', 'settings'):
            if name not in extra['frames']:
                parser.error('incomplete extra capture, missing ' + name)
            with Image.open(args.extra / (name + '.png')) as im:
                if im.size != (1280, 710):
                    parser.error('wrong capture geometry')
                if name == 'palette':
                    text[name] = ocr(im.crop((282, 48, 962, 478)), '6')
                elif name == 'start':
                    if 'echo first' not in ocr(im):
                        parser.error('missing initial marker in extra capture')
                else:
                    text[name] = ocr(im)
        rows.extend(extra_checks(text))
        meta['extra_frames'] = extra['frames']
    else:
        rows.extend((n, name, frame, None) for n, name, frame, _ in
                    extra_checks(dict.fromkeys(('find', 'palette', 'newtab', 'closed', 'settings'), '')))
    observations = {}
    if args.observations:
        record = json.loads(args.observations.read_text(encoding='utf8'))
        if not same_build(record, meta):
            parser.error('observations from a different build')
        observations = record['observations']
    if args.mutant:
        if 'UI-30' in observations:
            parser.error('duplicate measurement for UI-30')
        passed = next(value for number, _, _, value in rows if number == 1)
        observations['UI-30'], meta['mutant_xaml_sha256'] = measure_mutation(args.mutant, meta, passed)
    extended = {}
    for directory in args.scenario:
        for key, fields in measure_scenario(directory, meta).items():
            if key == 'extra':
                for scenario, passed in fields.items():
                    if scenario not in EXTRA_CHECKS or scenario in extended:
                        parser.error('invalid or duplicate measurement for ' + scenario)
                    extended[scenario] = passed
                continue
            if observations.setdefault(key, {}).keys() & fields.keys():
                parser.error('duplicate measurement for ' + key)
            observations[key].update(fields)
    rows.extend(extended_checks(extended))
    rows.extend(contracts(observations))
    report = summarize(rows, inventory())
    report['observations'] = observations
    report['capture'] = meta
    for c in report['checks']:
        source = c['frame'] + '.png' if c['frame'] != 'observations' else 'observations'
        print(f"{c['status'].upper():8} {c['id']} {c['test']} ({source})")
    for key, item in report['items'].items():
        print(f"{key} {item['status'].upper():8} {item['title']}")
    for label in ('totals', 'coverage'):
        counts = report[label]
        decided = counts['red'] + counts['green']
        if decided:
            print(f'{label} of {decided} measured: {100*counts["red"]/decided:.1f}% red, {100*counts["green"]/decided:.1f}% green')
        print(label, ' '.join(f'{key}={counts[key]}' for key in ('red', 'green', 'untested')))
    if args.json:
        args.json.write_text(json.dumps(report, indent=2) + '\n')
    return int(bool(report['totals']['red'] or (args.strict and report['coverage']['untested'])))


if __name__ == '__main__':
    raise SystemExit(main())
