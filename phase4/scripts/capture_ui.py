"""Capture live Terminal UI scenarios on an isolated, unlocked Windows test desktop."""
import argparse
import ctypes as C
from ctypes import wintypes as W
import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import tempfile
import time

from PIL import ImageGrab


def write_test_clipboard(hwnd, text):
    """Use only the disposable test desktop's empty clipboard."""
    u, k = C.windll.user32, C.windll.kernel32
    k.GlobalAlloc.restype = k.GlobalLock.restype = u.SetClipboardData.restype = W.HANDLE
    if not u.OpenClipboard(hwnd):
        raise C.WinError()
    try:
        if not u.EmptyClipboard():
            raise C.WinError()
        if text is None:
            return
        data = (text + '\0').encode('utf-16-le')
        handle = W.HANDLE(k.GlobalAlloc(2, len(data)))
        ptr = k.GlobalLock(handle)
        if not ptr:
            k.GlobalFree(handle)
            raise C.WinError()
        C.memmove(ptr, data, len(data))
        k.GlobalUnlock(handle)
        if not u.SetClipboardData(13, handle):
            k.GlobalFree(handle)
            raise C.WinError()
    finally:
        u.CloseClipboard()


def read_test_clipboard():
    u, k = C.windll.user32, C.windll.kernel32
    u.GetClipboardData.restype = k.GlobalLock.restype = W.HANDLE
    if not u.OpenClipboard(None):
        raise C.WinError()
    try:
        handle = W.HANDLE(u.GetClipboardData(13))
        ptr = k.GlobalLock(handle)
        if not ptr:
            return ''
        try:
            return C.wstring_at(ptr)
        finally:
            k.GlobalUnlock(handle)
    finally:
        u.CloseClipboard()


def portable_capture(exe, out, scenario, microsoft, tab_layout=None):
    """Run settings-changing scenarios only in a fresh unpackaged deployment."""
    if out.is_relative_to(exe.parent):
        raise ValueError('Keep captures outside the application bundle')
    with tempfile.TemporaryDirectory(prefix='open-terminal-ui-') as tmp:
        bundle = Path(tmp) / 'app'
        shutil.copytree(exe.parent, bundle, ignore=shutil.ignore_patterns('settings', '.portable'))
        (bundle / '.portable').touch()
        if tab_layout:
            (bundle / 'settings').mkdir()
            (bundle / 'settings/settings.json').write_text(json.dumps({'tabWidthMode': tab_layout}))
        elif scenario == 'scratchpad':
            (bundle / 'settings').mkdir()
            (bundle / 'settings/settings.json').write_text(json.dumps({
                'actions': [{'id': 'User.TestScratchpad', 'command': 'experimental.openScratchpad'}],
                'keybindings': [{'keys': 'ctrl+shift+f8', 'id': 'User.TestScratchpad'}]}))
        launch(bundle / exe.name, out, microsoft, False, scenario, tab_layout)


def maximize(is_maximized, win_up):
    """Wait for Windows to apply Win+Up, retrying once after shell startup."""
    for _ in range(2):
        if is_maximized():
            return
        win_up()
        for _ in range(12):
            time.sleep(.25)
            if is_maximized():
                # The frame can still be animating when IsZoomed first turns true.
                time.sleep(.5)
                return
    raise RuntimeError("Window did not maximize")


def launch(exe, out, microsoft, extra, scenario=None, tab_layout=None):
    u = C.windll.user32
    if scenario == 'dpi':
        if not u.SetThreadDpiAwarenessContext(C.c_void_p(-4)):
            raise C.WinError()
        if u.GetSystemMetrics(80) != 2 or (u.GetSystemMetrics(78), u.GetSystemMetrics(79)) != (3200, 1200):
            raise RuntimeError('Expected 1280x800 primary and adjacent 1920x1200 secondary')
    else:
        u.SetProcessDPIAware()
    if (u.GetSystemMetrics(0), u.GetSystemMetrics(1)) != (1280, 800):
        raise RuntimeError("Use a 1280x800 primary display at 100% scaling")
    xaml = exe.with_name('Microsoft.UI.Xaml.dll')
    identity = {'sha256': hashlib.sha256(exe.read_bytes()).hexdigest(),
                'xaml_sha256': hashlib.sha256(xaml.read_bytes()).hexdigest() if xaml.is_file() else None}
    process = subprocess.Popen([str(exe)], cwd=exe.parent)
    captured = []
    measurements = {}

    def bounds():
        rect = W.RECT()
        if not u.GetWindowRect(owned(), C.byref(rect)):
            raise C.WinError()
        return [rect.left, rect.top, rect.right, rect.bottom]

    def windows():
        result = []
        @C.WINFUNCTYPE(W.BOOL, W.HWND, W.LPARAM)
        def collect(hwnd, _):
            pid = W.DWORD()
            u.GetWindowThreadProcessId(hwnd, C.byref(pid))
            if pid.value == process.pid and u.IsWindowVisible(hwnd) and not u.GetWindow(hwnd, 4):
                result.append(hwnd)
            return True
        u.EnumWindows(collect, 0)
        return result

    def owned():
        pid = C.c_ulong()
        hwnd = u.GetForegroundWindow()
        u.GetWindowThreadProcessId(hwnd, C.byref(pid))
        return hwnd if pid.value == process.pid and process.poll() is None else None

    def guard():
        if not owned():
            raise RuntimeError("Test process lost foreground or exited, stopping input")

    def chord(*keys):
        guard()
        for key in keys:
            u.keybd_event(key, 0, 0, 0)
        for key in reversed(keys):
            u.keybd_event(key, 0, 2, 0)
        time.sleep(.35)

    def type_keys(word):
        for char in word:
            guard()
            key = ord(char.upper())
            u.keybd_event(key, 0, 0, 0)
            u.keybd_event(key, 0, 2, 0)
            time.sleep(.035)

    def marker(word):
        type_keys('echo ' + word)
        chord(13)

    def click(x, y=15, right=False):
        guard()
        u.SetCursorPos(x, y)
        time.sleep(.15)
        guard()
        u.mouse_event(8 if right else 2, 0, 0, 0, 0)
        u.mouse_event(16 if right else 4, 0, 0, 0, 0)
        time.sleep(.45)

    def move_pressed(x, y):
        # SetCursorPos alone can move the cursor without delivering a drag
        # to a XAML island. Both drag scenarios use the primary monitor.
        guard()
        u.mouse_event(0x8001, int((x + .5) * 65536 / 1280),
                      int((y + .5) * 65536 / 800), 0, 0)

    def snap(name):
        time.sleep(.65)
        guard()
        ImageGrab.grab().crop((0, 0, 1280, 752 if scenario == 'settings' else 710)).save(out / (name + '.png'))
        captured.append(name)

    try:
        for _ in range(120):
            if owned():
                break
            time.sleep(.25)
        guard()
        if u.GetDpiForWindow(owned()) != 96:
            raise RuntimeError("Expected 96 DPI")
        # The host can own the foreground before the first shell is accepting input.
        time.sleep(4)
        guard()
        maximize(lambda: u.IsZoomed(owned()), lambda: chord(0x5B, 0x26))
        ctrl, shift, alt = 17, 16, 18
        if tab_layout:
            measurements['tabWidthMode'] = tab_layout
            samples = measurements['samples'] = []
            for count in range(1, 4):
                if count > 1:
                    chord(ctrl, shift, 84)
                    time.sleep(3)
                guard()
                result = subprocess.run(
                    ['powershell.exe', '-NoProfile', '-NonInteractive', '-File',
                     str(Path(__file__).with_name('inspect_tab_layout.ps1')), str(owned())],
                    capture_output=True, check=True, timeout=30,
                    creationflags=subprocess.CREATE_NO_WINDOW)
                sample = json.loads(result.stdout)
                if sample['dpi'] != 96 or len(sample['tabs']) != count:
                    raise RuntimeError(f'Expected {count} tabs at 96 DPI')
                snap(f'tabs{count}')
                samples.append(sample)
            return
        marker('first')
        snap('start')
        if scenario in ('tab-targets', 'close-all', 'middle-close', 'middle-away'):
            chord(ctrl, shift, 84)
            time.sleep(4)
            marker('second')
            snap('second')
            if scenario == 'close-all':
                click(1256)
                snap('confirm')
                click(565, 426)  # Primary Close all button in either dialog
                try:
                    measurements['exit_code'] = process.wait(timeout=10)
                except subprocess.TimeoutExpired:
                    measurements['exit_code'] = None
                return
            if scenario in ('middle-close', 'middle-away'):
                guard()
                u.SetCursorPos(92, 15)
                time.sleep(.15)
                guard()
                u.mouse_event(32, 0, 0, 0, 0)
                try:
                    time.sleep(.1)
                    if scenario == 'middle-away':
                        snap('pressed')
                        for y in range(15, 120, 5):
                            guard()
                            u.SetCursorPos(92, y)
                            time.sleep(.04)
                        snap('outside')
                finally:
                    u.mouse_event(64, 0, 0, 0, 0)
            else:
                click(24)
                marker('icon')
                snap('icon')
                chord(ctrl, alt, 50)
                snap('secondAgain')
                click(185)
                marker('padding')
                snap('padding')
                chord(ctrl, alt, 50)
                snap('beforeClose')
                click(226)  # Inactive tab's close button
            time.sleep(1)
            marker('alive')
            snap('remaining')
            return
        if scenario == 'dpi':
            chord(ctrl, shift, 84)
            time.sleep(4)
            marker('second')
            chord(ctrl, alt, 49)
            snap('beforeMove')
            measurements['dpi'] = [u.GetDpiForWindow(owned())]
            chord(0x5B, shift, 0x27)  # Win+Shift+Right
            time.sleep(2)
            measurements['dpi'].append(u.GetDpiForWindow(owned()))
            measurements['bounds'] = bounds()
            if measurements['dpi'] != [96, 144] or bounds()[0] < 1200:
                raise RuntimeError('Window did not move between 100% and 150% scaling')

            def secondary(name):
                time.sleep(.8)
                guard()
                ImageGrab.grab(all_screens=True).crop((1280, 0, 3200, 1120)).save(out / (name + '.png'))
                captured.append(name)

            secondary('afterMove')
            click(1280 + 520, 21)
            marker('target')
            secondary('afterClick')
            chord(ctrl, alt, 49)
            secondary('firstAgain')
            chord(ctrl, alt, 50)
            secondary('secondAgain')
            chord(0x5B, shift, 0x25)  # Return to the primary for subsequent runs.
            return
        if scenario == 'scratchpad':
            chord(ctrl, shift, 119)  # F8
            time.sleep(2)
            snap('scratchpad')
            chord(shift, 65)
            type_keys('lpha')
            snap('scratchpadText')
            return
        if scenario == 'settings':
            chord(ctrl, 188)
            time.sleep(3)
            snap('startup')
            click(1207, 463)  # Expand and collapse Launch size
            snap('launch')
            click(442, 527)  # Columns
            chord(0x26)  # Up
            snap('increment')
            chord(0x28)  # Down
            click(1207, 463)
            snap('restored')
            for name, row in [('interaction', 1), ('appearance', 2), ('actions', 6),
                              ('profile', 11), ('defaults', 10), ('rendering', 4),
                              ('compatibility', 5), ('newtabmenu', 7), ('extensions', 8),
                              ('color', 3)]:
                click(74, 143 + 40 * row)
                snap(name)
            click(424, 242)  # Built-in Campbell scheme
            snap('edit')
            click(370, 54)  # Return via the parent breadcrumb
            snap('back')
            click(74, 143)
            click(86, 95)
            type_keys('theme')
            # The search refresh and popup layout run asynchronously.
            time.sleep(5)
            snap('found')
            click(83, 133)
            time.sleep(1)
            snap('chosen')
            return
        if scenario in ('profile', 'theme', 'keybinding'):
            measurements['settings_pane'] = 320
            # This path must never save to an existing user profile.
            settings = exe.parent / 'settings/settings.json'
            if not exe.with_name('.portable').is_file() or not settings.is_file():
                raise RuntimeError('No portable settings file appeared, aborting edits')

            def profiles():
                return {p['guid']: p.get('name') for p in
                        json.loads(settings.read_text(encoding='utf-8-sig'))['profiles']['list']}

            def scroll_profiles():
                # The expanded navigation pane scrolls below Azure Cloud Shell.
                guard()
                u.SetCursorPos(145, 555)
                time.sleep(.2)
                guard()
                u.mouse_event(0x800, 0, 0, -480, 0)
                time.sleep(.65)

            before = profiles()
            if list(before.values()) != ['Windows PowerShell', 'Command Prompt', 'Azure Cloud Shell']:
                raise RuntimeError('Unexpected profiles, check navigation coordinates')
            chord(ctrl, 188)
            time.sleep(4)
            if scenario == 'profile':
                scroll_profiles()
            snap('settings')
            if scenario == 'keybinding':
                if microsoft:
                    click(77, 383)  # Actions
                    click(377, 128)  # Add new
                    click(387, 243)  # Add keybinding
                else:
                    click(77, 383)
                    click(377, 118)
                    click(383, 235)
                    click(396, 235)
                chord(ctrl, shift, 84)
                snap('proposed')
                click(*((548, 242) if microsoft else (732, 238)))
                snap('conflict')
                chord(27)
                snap('dismissed')
                click(*((507, 242) if microsoft else (644, 238)))
                click(1110, 724)  # Save
                time.sleep(2)
                chord(ctrl, shift, 87)
                snap('original')
                chord(ctrl, shift, 84)
                time.sleep(4)
                marker('second')
                snap('shortcut')
                chord(ctrl, alt, 49)
                snap('firstAgain')
                return
            if scenario == 'theme':
                appearance = (77, 224)
                click(*appearance)
                snap('dark')
                if microsoft:
                    click(1229, 106)
                    click(1046, 256)
                else:
                    click(1070, 107)
                    click(1127, 209)
                click(1110, 724)  # Save, wait for the settings reload
                time.sleep(2)
                click(*appearance)
                snap('light')
                saved = json.loads(settings.read_text(encoding='utf-8-sig'))
                measurements['saved_theme'] = saved.get('theme')
                return
            click(72, 677)  # Add a new profile
            click(420, 87)  # New empty profile
            time.sleep(2)
            snap('created')
            click(1128, 115)  # Expand Name
            click(415, 173)
            chord(ctrl, 65)
            chord(shift, 84)
            type_keys('rial')
            time.sleep(1)
            snap('renamed')
            if microsoft:
                # The expanded editor commits when it loses keyboard focus.
                chord(9)
                snap('committed')
            click(1110, 724)  # Save
            time.sleep(2)
            chord(ctrl, shift, 87)
            time.sleep(1)
            chord(ctrl, 188)
            time.sleep(2)
            scroll_profiles()
            snap('reopened')
            saved = profiles()
            measurements['count_delta'] = len(saved) - len(before)
            measurements['created_names'] = [saved[k] for k in saved.keys() - before.keys()]
            return
        if scenario == 'accessibility':
            def inspect():
                guard()
                result = subprocess.run(
                    ['powershell.exe', '-NoProfile', '-NonInteractive', '-File',
                     str(Path(__file__).with_name('inspect_ui.ps1')), str(owned())],
                    capture_output=True, check=True, timeout=25,
                    creationflags=subprocess.CREATE_NO_WINDOW)
                return json.loads(result.stdout)

            chord(ctrl, shift, 84)
            time.sleep(4)
            marker('second')
            snap('twoTabs')
            samples = [inspect()]
            for key, name in [(49, 'firstAgain'), (50, 'secondAgain')]:
                chord(ctrl, alt, key)
                snap(name)
                samples.append(inspect())
            measurements['focus_samples'] = samples
            return
        if scenario == 'windows':
            measurements['initial_bounds'] = bounds()
            chord(alt, 13)
            snap('fullscreen')
            measurements['fullscreen_bounds'] = bounds()
            chord(alt, 13)
            snap('restored')
            measurements['restored_bounds'] = bounds()
            original = owned()
            counts = measurements['windows'] = [len(windows())]
            chord(ctrl, shift, 78)
            time.sleep(3)
            counts.append(len(windows()))
            snap('secondWindow')
            if counts == [1, 2] and owned() != original and owned() in windows():
                type_keys('exit')
                chord(13)
                time.sleep(2)
                counts.append(len(windows()))
                if original == owned():
                    marker('alive')
                    snap('originalWindow')
            return
        if scenario == 'clipboard':
            # Run only on a disposable desktop with clipboard sharing disabled.
            if u.CountClipboardFormats():
                raise RuntimeError('Clipboard is in use, skipping clipboard scenario')
            try:
                write_test_clipboard(owned(), 'echo alpha\r\necho beta')
                chord(ctrl, shift, 86)
                snap('warning')
                chord(27)
                snap('afterCancel')
                write_test_clipboard(owned(), 'echo café')
                chord(ctrl, shift, 86)
                chord(13)
                snap('unicode')
                write_test_clipboard(owned(), None)
                guard()
                # 9x19 cell grid. Select the four characters on the output row.
                u.SetCursorPos(10, 162)
                time.sleep(.15)
                u.mouse_event(2, 0, 0, 0, 0)
                try:
                    for x in range(11, 42, 3):
                        move_pressed(x, 162)
                        time.sleep(.04)
                finally:
                    u.mouse_event(4, 0, 0, 0, 0)
                snap('selected')
                chord(ctrl, shift, 67)
                copied = read_test_clipboard()
                if len(copied) < 32:
                    measurements['copied'] = copied
            finally:
                if owned():
                    write_test_clipboard(owned(), None)
            return
        if scenario in ('tabs', 'drag'):
            def rename(x, name):
                guard()
                u.SetCursorPos(x, 15)
                time.sleep(.2)
                for _ in range(2):
                    guard()
                    u.mouse_event(2, 0, 0, 0, 0)
                    u.mouse_event(4, 0, 0, 0, 0)
                    time.sleep(.09)
                snap(name + 'Editor')
                chord(shift, ord(name[0]))
                type_keys(name[1:])
                snap(name + 'Edited')
                chord(13)
                snap(name + 'Renamed')
            rename(92, 'Alpha')
            if scenario == 'drag':
                chord(ctrl, shift, 84)
                time.sleep(4)
                marker('second')
                rename(340, 'Beta')
                snap('beforeDrag')
                guard()
                u.SetCursorPos(72, 15)
                time.sleep(.15)
                u.mouse_event(2, 0, 0, 0, 0)
                try:
                    for x in range(72, 430, 6):
                        move_pressed(x, 15)
                        time.sleep(.045)
                    time.sleep(.5)
                    snap('dragging')
                finally:
                    u.mouse_event(4, 0, 0, 0, 0)
                snap('afterDrag')
                click(340)
                marker('target')
                snap('active')
                return
            chord(ctrl, shift, 68)
            time.sleep(4)
            snap('duplicate')
            chord(ctrl, shift, 87)
            time.sleep(1)
            snap('remaining')
            return
        if scenario in ('palette', 'palette-click'):
            chord(ctrl, shift, 80)
            type_keys('duplicate tab')
            snap('filtered')
            if scenario == 'palette-click':
                click(451, 96)
            else:
                chord(13)
            time.sleep(4)
            snap('executed')
            return
        if extra:
            # Open each temporary surface from a single clean tab, then dismiss it.
            chord(ctrl, shift, 70)
            snap('find')
            chord(27)
            chord(ctrl, shift, 80)
            snap('palette')
            chord(27)
            chord(ctrl, shift, 84)
            time.sleep(4)
            snap('newtab')
            chord(ctrl, shift, 87)
            snap('closed')
            chord(ctrl, 188)
            time.sleep(3)
            snap('settings')
            return
        click(269)
        time.sleep(4)
        marker('second')
        snap('plus')
        click(95)
        snap('click')
        chord(ctrl, alt, 49)
        snap('number')
        try:
            u.keybd_event(ctrl, 0, 0, 0)
            chord(9)
            snap('switcher')
        finally:
            u.keybd_event(ctrl, 0, 2, 0)
        snap('cycle')
        chord(ctrl, alt, 50)
        click(95, right=True)
        snap('context')
        chord(27)
        click(539)
        snap('menu')
        chord(27)
        chord(ctrl, shift, 50)
        time.sleep(1)
        snap('cmd')
        chord(ctrl, shift, 87)
        snap('back')
        click(1256)
        snap('dialog')
        chord(27)
        snap('cancel')
        chord(alt, shift, 68)
        time.sleep(2)
        snap('split')
        click(940, 200)
        marker('right')
        snap('target')
        chord(ctrl, shift, 87)
        time.sleep(1)
        snap('teardown')
    finally:
        if process.poll() is None:
            process.terminate()
            process.wait(timeout=10)
        (out / 'capture.json').write_text(json.dumps({
            **identity, 'measurements': measurements, 'scenario': scenario,
            'frames': captured, 'microsoft': microsoft}, indent=2))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('exe', type=Path)
    parser.add_argument('out', type=Path)
    parser.add_argument('--microsoft', action='store_true')
    modes = parser.add_mutually_exclusive_group()
    modes.add_argument('--tab-layout', choices=['equal', 'titleLength', 'compact'],
                       help='measure Win32 and UI Automation geometry for one to three tabs')
    modes.add_argument('--scenario', choices=['tab-targets', 'middle-close', 'middle-away', 'close-all', 'dpi', 'settings', 'profile', 'theme', 'keybinding', 'scratchpad', 'accessibility', 'windows', 'tabs', 'drag', 'clipboard', 'palette', 'palette-click'])
    modes.add_argument('--extra', action='store_true', help='capture search, palette, tabs and settings separately')
    args = parser.parse_args()
    args.out.mkdir(parents=True)
    if args.tab_layout:
        portable_capture(args.exe.resolve(), args.out.resolve(), 'tab-layout', args.microsoft, args.tab_layout)
    elif args.scenario in ('settings', 'profile', 'theme', 'keybinding', 'scratchpad'):
        portable_capture(args.exe.resolve(), args.out.resolve(), args.scenario, args.microsoft)
    else:
        launch(args.exe.resolve(), args.out.resolve(), args.microsoft, args.extra, args.scenario)
