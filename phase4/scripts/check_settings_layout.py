"""Check 96-DPI Settings captures against the Windows Terminal reference."""
import argparse
from pathlib import Path
from PIL import Image, ImageChops


def checks(folder):
    def load(page):
        with Image.open(folder / (page + '.png')) as im:
            if im.size != (1280, 752):
                raise ValueError(f'{page} requires a 1280×752 Settings capture at 100%')
            return im.convert('RGB')

    def ink(im, box):
        return sum(im.crop(box).convert('L').histogram()[100:])

    def different(im, a, b):
        return max(abs(x - y) for x, y in zip(im.getpixel(a), im.getpixel(b))) >= 5

    def heading(im):
        return ink(im, (335, 38, 440, 67)) > 300 and ink(im, (335, 43, 358, 67)) > 100

    startup, appearance = load('startup'), load('appearance')
    yield 'Startup heading', heading(startup)
    yield 'Settings tab gear', ink(startup, (256, 6, 274, 24)) > 80
    yield 'Default profile icon', ink(startup, (1017, 100, 1037, 114)) > 40
    yield 'Profile menu icons', all(ink(startup, (15, y-9, 33, y+9)) > 15
                                    for y in (583, 623, 663))
    yield 'Search field and query glyph', (ink(startup, (24, 84, 175, 106)) > 130 and
                                          ink(startup, (273, 84, 298, 106)) > 8)
    yield 'Navigation icons', all(ink(startup, (13, y-11, 35, y+11)) > 10
                                  for y in range(143, 464, 40))
    yield 'Selection follows Appearance', (different(startup, (5, 143), (5, 223)) and
                                          different(appearance, (5, 143), (5, 223)) and
                                          different(startup, (5, 143), (5, 125)) and
                                          different(appearance, (5, 223), (5, 205)))
    yield 'Full-width cards with gutters', all(
        different(appearance, (x, y), (x, 141))
        for x in (342, 967, 1260) for y in (105, 167, 234))
    yield 'Aligned combo boxes', all(
        different(appearance, (1010, y), (998, y)) and
        ink(appearance, (1227, y-7, 1244, y+7)) > 4
        for y in (107, 175))
    yield 'Wrapped IME help', (ink(startup, (351, 262, 626, 277)) > 270 and
                               ink(startup, (981, 241, 1004, 280)) == 0)
    yield 'Launch expanders collapsed', (ink(startup, (350, 447, 455, 474)) > 65 and
                                          ink(startup, (350, 514, 490, 538)) > 80 and
                                          ink(startup, (340, 575, 1260, 665)) == 0)
    launch = load('launch')
    yield 'Launch number fields have row and column spacing', all(
        different(launch, (476, y), (414, y)) and
        different(launch, (476, y), (476, 547)) and
        ink(launch, (427, y - 10, 457, y + 10)) > 20 and
        ink(launch, (463, y - 10, 479, y + 10)) > 6 and
        ink(launch, (409, y - 10, 427, y + 10)) == 0
        for y in (527, 567))
    # The current value in the expander header must follow the edit. Avoid
    # comparing the entry itself, whose caret and focus state can change.
    summary = (1170, 451, 1220, 475)
    before = launch.crop(summary)
    yield 'Launch size summary follows edits and resets', (
        ink(before, (0, 0, 50, 24)) > 40 and
        ImageChops.difference(load('increment').crop(summary), before).getbbox() is not None and
        ImageChops.difference(load('restored').crop(summary), startup.crop(summary)).getbbox() is None)
    yield 'Toggle states and thumb positions', (
        ink(appearance, (1160, 231, 1200, 255)) > 30 and
        different(appearance, (1235, 243), (1215, 243)) and
        different(appearance, (1215, 379), (1235, 379)) and
        different(appearance, (1210, 243), (1205, 233)))
    yield 'Footer buttons and pinned JSON link', (
        different(startup, (1070, 720), (1040, 720)) and
        ink(startup, (44, 715, 175, 743)) > 90)
    yield 'Portable mode notice', ink(startup, (380, 715, 655, 741)) > 180
    actions = load('actions')
    yield 'Key chords in trailing column', (
        ink(actions, (1160, 138, 1260, 195)) > 105 and
        ink(actions, (435, 145, 570, 185)) == 0)
    for name in ('interaction', 'appearance', 'profile', 'actions'):
        im = load(name)
        yield f'{name.title()} page heading', (
            heading(im) and
            ImageChops.difference(im, startup).crop((335, 38, 520, 67)).getbbox() is not None)

    def pigments(im, box, contrast=85):
        red, green, blue = im.crop(box).split()
        high = ImageChops.lighter(red, ImageChops.lighter(green, blue))
        low = ImageChops.darker(red, ImageChops.darker(green, blue))
        return sum(ImageChops.subtract(high, low).histogram()[contrast + 1:])

    def palettes(im):
        return all(pigments(im, (347, y, 459, y + 44)) > 1400 for y in (159, 227, 295))

    color = load('color')
    yield 'Color table previews', palettes(color)
    edit = load('edit')
    yield 'Scheme detail and breadcrumb', (
        ink(edit, (476, 38, 613, 66)) > 220 and
        pigments(edit, (336, 85, 665, 239)) > 300)
    yield 'Breadcrumb returns to schemes', palettes(load('back'))
    extensions = load('extensions')
    yield 'Extension names and switches', all(
        ink(extensions, (390, y - 18, 628, y + 18)) > 350 and
        pigments(extensions, (1160, y - 11, 1214, y + 11)) > 420
        for y in (178, 246, 314, 382))
    yield 'Extension icons', all(pigments(extensions, (350, y - 16, 388, y + 16), 38) > 160
                                for y in (178, 246))
    found = load('found')
    yield 'Suggestion list overlays the menu', (
        ink(found, (51, 120, 171, 146)) > 140 and
        ink(found, (51, 444, 269, 466)) > 150 and
        ink(found, (47, 573, 184, 594)) > 160)
    yield 'Search result icons and profile names', (
        all(ink(found, (29, y-10, 52, y+10)) > 12 for y in (134, 174, 214)) and
        pigments(found, (29, 244, 52, 264)) > 65 and
        ink(found, (55, 254, 182, 270)) > 180)
    chosen = load('chosen')
    yield 'Selecting theme opens Appearance', (
        heading(chosen) and ink(chosen, (1160, 231, 1200, 255)) > 30 and
        different(chosen, (1235, 243), (1215, 243)) and
        different(chosen, (5, 223), (5, 205)))
    for page in ('rendering', 'compatibility', 'newtabmenu', 'defaults'):
        im = load(page)
        name = 'New Tab Menu' if page == 'newtabmenu' else page.title()
        yield f'{name} page content changes', (
            heading(im) and
            ink(im, (336, 76, 1256, 682)) > 500 and
            sum(ImageChops.difference(im, startup).crop((336, 76, 1256, 682))
                .convert('L').histogram()[60:]) > 2000)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('captures', nargs='+', type=Path)
    failures = 0
    for folder in parser.parse_args().captures:
        results = list(checks(folder))
        for name, passed in results:
            print('GREEN' if passed else 'RED  ', name)
        red = sum(not passed for _, passed in results)
        failures += red
        print(f'{folder.name}: {len(results)-red} green, {red} red')
    return int(bool(failures))


if __name__ == '__main__':
    raise SystemExit(main())
