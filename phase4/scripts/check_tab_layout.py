"""Compare the tab and drag-bar rectangles of two Windows 11 captures."""
import argparse
import json
from pathlib import Path


MODES = ('equal', 'titleLength', 'compact')


def geometry(record, mode, microsoft):
    if (record['scenario'] != 'tab-layout' or record['microsoft'] is not microsoft
            or record['measurements']['tabWidthMode'] != mode):
        raise ValueError('Wrong application, scenario or tab width mode')
    samples = record['measurements']['samples']
    if len(samples) != 3:
        raise ValueError('Expected captures with one, two and three tabs')
    hosts, tabs, bars = [], [], []
    for count, sample in enumerate(samples, 1):
        items = sample['tabs']
        if (sample['dpi'] != 96 or len(items) != count
                or [t['selected'] for t in items] != [False] * (count - 1) + [True]):
            raise ValueError(f'Expected {count} tabs with the last selected at 96 DPI')
        host, *children = sample['windows']
        bar, = [w for w in children if w['window_class'] == 'DRAG_BAR_WINDOW_CLASS' and w['visible']]
        hosts.append(host['rect'])
        tabs.append([t['rect'] for t in items])
        bars.append(bar['rect'])
        for x, y, width, height in [hosts[-1], bars[-1], *tabs[-1]]:
            if width <= 0 or height <= 0:
                raise ValueError('Empty layout bounds')
    # Selected tab bounds can include overhang. Measure the actual space
    # consumed by an additional tab from the next control in the row.
    steps = [b[0] - a[0] for a, b in zip(bars, bars[1:])]
    return hosts, tabs, bars, steps


def compare(root):
    builds = {}
    failures = 0
    for mode in MODES:
        results = []
        for app in ('ms', 'open'):
            path = root / f'{app}-{mode}' / 'capture.json'
            record = json.loads(path.read_bytes())
            identity = record['sha256'], record['xaml_sha256']
            if not all(identity) or builds.setdefault(app, identity) != identity:
                raise ValueError(f'Missing or inconsistent build identity in {path}')
            results.append(geometry(record, mode, app == 'ms'))
        if builds['ms'] == builds['open']:
            raise ValueError('Expected distinct builds')
        reference, candidate = results
        if reference[0] != candidate[0]:
            raise ValueError(f'Window bounds differ in {mode}')
        match = reference == candidate
        failures += not match
        print(f'{"GREEN" if match else "RED"} {mode}  '
              f'added pixels per tab, Windows Terminal {reference[3]}, OpenTerminal {candidate[3]}')
    print(f'{len(MODES) - failures} green, {failures} red')
    return int(bool(failures))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('captures', type=Path)
    args = parser.parse_args()
    try:
        raise SystemExit(compare(args.captures))
    except (OSError, KeyError, TypeError, ValueError) as error:
        parser.error(str(error))
