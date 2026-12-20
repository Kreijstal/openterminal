# OpenTerminal UI port checklist

Keep **tab selection, dialog completion and pane focus** under regression coverage. A click must never leave the user typing into the wrong shell. Keep existing application handlers and fix the shared control or input path where the failure occurs.

[Windows results](UI-RESULTS.md) · [Source index](UI-SOURCES.md) · [Runtime roadmap](../phase3/ROADMAP.md) · [Integration tests](README.md)

## Run the red/green suite

Every UI ID below has a probe. The labels in the original audit describe observations at the time of the audit. Use the runner for current results. A green probe establishes only its stated assertion. Keep the broader checklist open until the full acceptance criteria pass.

The suite has a fixed denominator of **46 checks** over **30 groups**. The first 25 come from the core and extra captures. Eight more exercise tab hit targets, close actions and palette execution. The remaining 13 use [measurement contracts](ui-contracts.json). An omitted scenario stays untested. Each line in the original checklist describes a broader area to explore.

The original Windows 11 UCRT64 package scored **13 red, 11 green, 22 untested** when replayed with this suite. The original run covered 25 checks. A missing confirmation blocked the Escape check. The other 21 checks were added later. The [comparison](UI-RESULTS.md) records the current OpenTerminal and Windows Terminal 1.25.3131.0 results.

### Capture after each build

Use a disposable, unlocked Windows desktop with no other Terminal processes, a 1280×800 primary screen at 100%, English UI, default dark theme, US keyboard, default key bindings, one initial Windows PowerShell 5.1 tab and no custom startup commands. Install Pillow for native Windows Python. The runner sends keystrokes to the foreground test process, captures the desktop and terminates the instance it spawned. Use a fresh output directory for each run. Keep screenshots outside Git and review them for private information before sharing.

From the OpenTerminal root, run these commands with the path to the freshly deployed executable and its matching DLLs. Add `--microsoft` to both capture commands for the reference build. The two builds have different tab widths. Check the click coordinates again after changing layout or fonts.

```sh
python phase4/scripts/capture_ui.py PATH/WindowsTerminal.exe run/core
python phase4/scripts/capture_ui.py PATH/WindowsTerminal.exe run/extra --extra
python3 -B phase4/scripts/check_ui.py run/core --extra run/extra --json run/results.json
python3 -B -m unittest phase4.tests.test_check_ui
```

The checker needs Pillow and Tesseract with English data on PATH. It can run on Linux after copying both capture directories. The replay tests the captured build only. Capture again to measure a fix. Inspect flagged frames for OCR, timing, layout and focus errors. Pane failures after an invisible modal may share a cause. Isolate that case before attributing a failure to a specific subsystem.

### Compare the Settings menu

Capture the same Settings pages in an isolated portable copy of each application.
The run expands Launch size, opens Campbell, navigates back and searches for the application theme.
The Settings scenario uses the full 1280×752 application area at 96 DPI, including the
footer. Keep the primary monitor unobstructed. A notification covering Save will
make the footer check fail. The checker uses Pillow and exits with status 1 if any
check is red. These checks cover geometry and visible text placement. The profile,
theme and keybinding scenarios below verify editing and persistence.

```sh
python phase4/scripts/capture_ui.py PATH/WindowsTerminal.exe run/settings --scenario settings
python phase4/scripts/capture_ui.py REFERENCE/WindowsTerminal.exe run/reference --scenario settings --microsoft
python3 -B phase4/scripts/check_settings_layout.py run/reference run/settings
```

### Additional scenarios

Use an isolated Windows desktop with clipboard sharing turned off. Start with an empty clipboard.
The clipboard test writes two harmless echo commands, cancels the warning, selects and copies
the output of a separate Unicode echo, and clears the test clipboard. The windows test counts
visible unowned windows in the launched process. The accessibility test needs Windows PowerShell
and [inspect_ui.ps1](scripts/inspect_ui.ps1) beside the capture script. It reads a separate
UI Automation client’s view of the tab strip and focused shell. It checks the
[TermControl role and class](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalControl/TermControlAutomationPeer.cpp#L275-L284),
tracks the runtime ID through a tab switch and back, and compares selection with two
independent shell markers. Earlier single-sample captures leave UI-24 untested.

The profile, keybinding, theme and scratchpad scenarios each create a fresh temporary copy
of the unpackaged bundle with a `.portable` marker. They exclude existing
settings. Keep the output directory outside that bundle. Profile creation starts with the
three built-in profiles. It checks the new GUID, the saved name and the reopened menu.
The conflict test cancels an attempt to reassign Ctrl+Shift+T, saves, and checks that the
original shortcut still opens a separate shell. Scratchpad uses a temporary Ctrl+Shift+F8 binding.

The DPI scenario needs a second 1920×1200 screen at 150% immediately to the right of the
primary, with the top edges aligned. It verifies both window DPI values, the physical height
of the tab strip and the receiving shell after a click. A single-screen run can omit that
scenario and will leave UI-28 untested.

Run these in Bash on Windows with native Python on PATH. Use a fresh directory for each
build. For the reference run add `--microsoft` to each capture command, including the loop.
Use the unpackaged Microsoft build with its matching DLLs. The reference uses a separate
shortcut conflict flyout. Its profile edit needs Tab
before Save. Use a disposable bundle for both applications.

```bash
set -e
exe=PATH/WindowsTerminal.exe
python phase4/scripts/capture_ui.py "$exe" run/core
python phase4/scripts/capture_ui.py "$exe" run/extra --extra
for scenario in tab-targets middle-close middle-away close-all tabs drag palette palette-click \
                windows clipboard accessibility profile keybinding theme scratchpad dpi
do
  python phase4/scripts/capture_ui.py "$exe" "run/scenarios/$scenario" --scenario "$scenario"
done
```

The middle-away case holds the middle button on an inactive tab and moves into the shell.
Both tabs must still be visible while the button is down. Releasing it must close the original
tab and leave the other shell accepting input. The close-all case requires a visible confirmation
and a normal process exit after clicking its primary action.

The Microsoft stable build did not open scratchpad in this run. The checker records
the text reaching the shell as red. The [pinned feature definition](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/features.xml#L135-L144)
enables this pane for Dev and Canary. Keep this optional capability separate when
comparing the 44 shared behaviors. UI-30 requires a local mutation, so a Microsoft
reference run leaves it untested.

To test UI-30, build a second DLL from a temporary source copy with the single
`layout_.RequestSelection();` call removed from `TabViewItemObject::InvokeIslandTapEvent`.
Run the core capture against a separate deployment with that DLL, then add
`--mutant run/mutant-core` to the checker. A valid mutation test uses the same executable
and a distinct XAML DLL. Both shells must be present and keyboard selection must work in the
mutant. The control must accept the click and the mutant must leave the second marker visible.

After the mutation capture, replay everything from the OpenTerminal root. A red result
exits 1. Strict mode also exits 1 for missing evidence. Setup errors, incomplete recordings
and mixed executable or runtime hashes stop the run.

```bash
args=()
for dir in run/scenarios/*; do args+=(--scenario "$dir"); done
python3 -B phase4/scripts/check_ui.py run/core --extra run/extra "${args[@]}" \
  --mutant run/mutant-core --strict --json run/results.json
```

### Record independent measurements

[Additional contracts](ui-contracts.json) specify an action and expected measurements for each area outside the core and extra captures. Use `--observations run/observed.json` for independent measurements. Copy both `sha256` and `xaml_sha256` from the matching capture.json. The two hashes cover the executable and the local Microsoft.UI.Xaml.dll. Keep the rest of the deployment unchanged. Omit unmeasured values and avoid supplying fields already covered by a scenario.

```json
{"sha256":"<executable digest>","xaml_sha256":"<XAML DLL digest>","observations":{"UI-15":{"warning_visible":false}}}
```

A known mismatch is red. Missing evidence or a blocked prerequisite is untested. A group is green only when every registered check for it passes. Percentages use only measured checks. The command exits 1 on any red result. Add `--strict` to fail on untested groups too. Invalid captures or setup errors stop the run. Run both captures for complete screenshot coverage.

## Scope and evidence

The Windows 11 RDP comparison used the UCRT64 OpenTerminal package `0.1.0.r249.g3169fc0-1` (app bundle `faa0a6a52aad44e3d8d0262e9903fa166f832afd`, OpenXAML `3169fc04df35333569b923ca81dbafb77627a970`) and Windows Terminal 1.25.3131.0 at 1280×800. The source index uses [the pinned Terminal fork](../phase2/upstreams.json), including fork features that may be absent from the Microsoft build. Reproduce on a fresh build before changing code.

The audit covers 92 public actions, one internal action and all 40 production XAML files in TerminalApp, TerminalControl, TerminalSettingsEditor and UIMarkdown. They contain 3,901 elements, 204 distinct tag names including property elements, 68 type/event pairs and 395 referenced resource keys. Counts describe usage. C++-created UI, dynamic bindings, feature flags, platform services and every possible interaction still need runtime checks.

**Failed** means observed on the original Windows package. **Stub** describes a code path that was incomplete in the audited revision. **Verify** means test first and port only the failing behavior. **Guard** means the basic path worked and needs regression coverage. Priorities reflect impact on everyday terminal use.

## P0 · Keep input and close actions predictable

- [ ] UI-01 **Failed · Select by clicking a tab.** Open PowerShell and CMD, mark both prompts and click the inactive label, icon and padding separately. Verify visual selection, window title, caret and next command all move together in maximized and restored windows. Clicking × must only close the target.
- [ ] UI-02 **Verify · Selection lifecycle.** Keep [TabViewObject and TabViewItemObject](../phase3/xamlcore/src/elements.h) synchronized through the hosted selection path. Synchronize index, item and visual state, raise SelectionChanged once, restore terminal focus and detach callbacks on removal. Test reselect, first/last removal, reorder and detached property behavior. Check [layout callbacks](../phase3/layout/src/advanced_controls.h) and right-button release after a reorder.
- [ ] UI-03 **Failed · Ctrl+Tab.** Trace NextTab and PrevTab through TerminalApp/TabManagement.cpp and CommandPalette.cpp. Compare disabled, in-order and MRU switcher modes. Check Ctrl+Shift+Tab, preview, Ctrl release, Escape cancellation and focus return. Preserve working Ctrl+Alt+number selection.
- [ ] UI-04 **Stub · Modal lifecycle.** Verify [ContentDialogAsyncOperation](../phase3/xamlcore/src/elements.h) and the [hosted dialog](../phase3/xamlcore/src/native_popups.cpp) for pending state, content measurement, focus trap, default/cancel buttons, closing deferral, single completion and focus restoration. Confirm which runtime handles each dialog in the deployed build.
- [ ] UI-05 **Failed · Close all.** Reproduce the tiny blank rectangle with two tabs or a split. Verify a legible centered and themed confirmation, keyboard navigation, Escape and Cancel preserving every session, and Close all terminating only the intended window. Repeat after resize.
- [ ] UI-06 **Failed · Pane targeting.** Split, click the right pane and type a marker. It appeared in the left pane. Check coordinates, capture, focus transfer and visible active border in [island input](../phase3/xamlcore/src/island_input_manager.cpp) and [focus](../phase3/xamlcore/src/xaml_focus.cpp). Repeat across DPI changes.
- [ ] UI-07 **Failed · Shortcut leakage.** Alt+Shift+D produced a split and inserted D into the prompt twice. Trace keydown, accelerator handling, translated character and keyup. Suppress only consumed characters. Retest ordinary input, dead keys, AltGr and IME.
- [ ] UI-08 **Failed · Pane teardown.** Ctrl+Shift+W after a split sometimes closed the window or left it unresponsive. Test isolated splits and splits after dismissing a dialog separately. Log focus, child exits and event lifetimes. One close must remove one pane and leave a responsive sibling. Repeat through the final pane and check process exit.

## P1 · Complete everyday UI

- [ ] UI-09 **Failed · Tab context menu.** TerminalApp/Tab.cpp assigns ContextFlyout. [OpenXAML stores it](../phase3/xamlcore/src/elements.h). Trace secondary click, ContextRequested, Shift+F10, placement and dismissal. Verify actions target the clicked tab even when inactive.
- [ ] UI-10 **Partial · Tab visuals.** The selected tab now has a continuous background and semibold title. The active PowerShell and Command Prompt icons match the reference. Verify inactive image placement, title-bar icon, hover, pressed, disabled and focus-visible states in light, dark and high contrast.
- [ ] UI-11 **Verify · Tab operations.** Double-click to rename, commit/cancel inline editing, reset title, choose/reset color, duplicate, middle-click close, close others/after and restore last closed. Check shell-driven titles, bell, progress and read-only indicators.
- [ ] UI-12 **Partial · Tab layout.** [Equal, Compact and Title length](UI-RESULTS.md#tab-strip-geometry) pass with up to three tabs at 96 DPI. Verify long titles, overflow scrolling, plus-button reachability under overflow, detach, reattach and moves between windows. Cancel drag without losing a session.
- [ ] UI-13 **Failed · Profile menu styling.** Replace the white text-only dropdown seen on dark theme. Align icons, selection, accelerator hints, separators, nested folders and hover feedback. Verify outside click, Escape and keyboard traversal.
- [ ] UI-14 **Verify · Palette and search.** Exercise command filtering, highlighted matches, empty results, action arguments, tab search, command-line mode, suggestions and quick fixes. Test arrow keys, Home/End, Enter, Escape, scrolling, recycled rows and focus restoration.
- [ ] UI-15 **Verify · Other dialogs.** Cover CloseReadOnlyDialog, MultiLinePasteDialog, LargePasteDialog, ControlNoticeDialog, UriErrorDialog and About. Test safe cancellation with harmless input. No paste should reach a shell before confirmation.
- [ ] UI-16 **Verify · Pane management.** Test horizontal/vertical splits, orientation changes, drag and keyboard resizing, minimum sizes, zoom/restore, directional focus, move/swap, close siblings, read-only mode, broadcast indicator and reconnect after shell exit.
- [ ] UI-17 **Verify · Terminal interaction.** Test ordinary and rectangular selection, word/line expansion, endpoint switching, mark mode, command/output selection, colored selection, hyperlinks, context menu, clipboard formats, paste and drag/drop of paths.
- [ ] UI-18 **Verify · Scrollback.** Check wheel, trackpad, thumb drag, page/line/top/bottom navigation, marks, search direction and match counts, clear/export buffer and working-directory actions. Verify the selected match stays visible.
- [ ] UI-19 **Verify · Window chrome.** Check caption buttons, activation, system menu, title drag, double-click maximize, resize edges, snap, minimize/restore, fullscreen, focus mode, always-on-top, opacity, font zoom/reset, color scheme and shader toggles.

## P2 · Settings, accessibility and platform integration

- [ ] UI-20 **Verify · Settings shell.** Open Settings by menu and keyboard. Navigate MainPage with pointer and keyboard, toggle the navigation pane, resize through adaptive breakpoints, follow links and open JSON. Validate Save, discard, validation failures, external updates and restart using a temporary profile.
- [ ] UI-21 **Verify · Global pages.** Change one reversible option on each of Launch, Interaction, GlobalAppearance, Rendering, Compatibility and Extensions. Test dependent control visibility, defaults, help links and actual application of saved values.
- [ ] UI-22 **Verify · Profiles.** Exercise AddProfile, duplicate, delete, default selection, orphaned profile handling, inheritance/reset, name, icon, command line, directory, appearance, terminal and advanced pages. Check font fallback, preview, background and contrast.
- [ ] UI-23 **Verify · Editors.** Test Actions, EditAction and KeyChordListener including conflicts, NewTabMenu tree editing, ColorSchemes and EditColorScheme, nullable colors, icon picker, common styles and invalid NumberBox input.
- [ ] UI-24 **Verify · Accessibility.** Compare UI Automation names, roles, selection, focus announcements and keyboard traversal with Narrator. Check focus rings, text scaling, high contrast, reduced motion, localization, RTL, combining text and emoji.
- [ ] UI-25 **Verify · Multiple windows.** Test identify, rename, summon, named routing, Quake mode, workspace persistence, session restore, multi-action sequences and Quit. Distinguish fork-only behavior and OS registration requirements from XAML failures.
- [ ] UI-26 **Verify · Optional surfaces.** Check feature flags before testing scratchpad, snippets, SaveSnippet, Markdown code blocks, teaching tips and workspace flyouts. Record disabled features separately. BreakIntoDebugger is developer-only and outside normal UI acceptance.

## Shared runtime work and regression tests

- [ ] UI-27 **Verify · Resources and templates.** Correlate missing visuals with XBF materialization, PRI lookup, x:Uid, x:Load, namescopes, resource precedence, template parts, bindings, collection updates, state transitions and theme changes. Check the [source index](UI-SOURCES.md) before adding a control.
- [ ] UI-28 **Verify · Rendering and input.** Compare swap-chain resize, clipping, stale frames, popup stacking and hit targets at 100%, 150% and 200% scale. Include monitor moves, RDP reconnection and repeated open/close cycles.
- [ ] UI-29 **Guard · Existing paths.** Preserve PowerShell launch, plus, Ctrl+Shift+T, profile-menu CMD, Ctrl+Alt+1/2, active/inactive ×, single-pane Ctrl+Shift+W, Ctrl+Shift+N, shell exit and last-tab teardown. Check the foreground executable path because both products use WindowsTerminal.exe.
- [ ] UI-30 **Guard · Automated coverage.** Extend [the control probes](../phase3/xamlcore/client/) with hosted click, gesture, switcher, modal and pane tests. Keep detached selection tests. Pair [input round trips](scripts/check_input_roundtrip.py) with [pane rendering](scripts/check_pane_render.py) and real Windows comparisons. Record before/after screenshots, selected index, focused element, receiving shell and exit status for each fix.

## Reference implementations

Match the pinned WinUI 2.8.4 behavior and Windows measurements first. Use WPF for shared control behavior and Avalonia for additional algorithms and test cases. Keep the existing C++ WinRT boundary. Preserve applicable license notices when adapting code.

### WPF

- P0 tab clicks — follow [TabItem](https://github.com/dotnet/wpf/blob/2ca037562c207924e53cfcc99286e523d3694de3/src/Microsoft.DotNet.Wpf/src/PresentationFramework/System/Windows/Controls/TabItem.cs) from mouse press to focus and compare [Selector](https://github.com/dotnet/wpf/blob/2ca037562c207924e53cfcc99286e523d3694de3/src/Microsoft.DotNet.Wpf/src/PresentationFramework/System/Windows/Controls/Primitives/Selector.cs) selection updates. Preserve WinUI’s detached control behavior.
- P0 pane focus and shortcuts — compare [EventRoute](https://github.com/dotnet/wpf/blob/2ca037562c207924e53cfcc99286e523d3694de3/src/Microsoft.DotNet.Wpf/src/PresentationCore/System/Windows/EventRoute.cs), [FocusManager](https://github.com/dotnet/wpf/blob/2ca037562c207924e53cfcc99286e523d3694de3/src/Microsoft.DotNet.Wpf/src/PresentationCore/System/Windows/Input/FocusManager.cs) and [KeyboardNavigation](https://github.com/dotnet/wpf/blob/2ca037562c207924e53cfcc99286e523d3694de3/src/Microsoft.DotNet.Wpf/src/PresentationFramework/System/Windows/Input/KeyboardNavigation.cs) when checking event order, handled keys and focus restoration.
- P1 menus — compare [ContextMenuService](https://github.com/dotnet/wpf/blob/2ca037562c207924e53cfcc99286e523d3694de3/src/Microsoft.DotNet.Wpf/src/PresentationFramework/System/Windows/Controls/ContextMenuService.cs) for target selection and keyboard invocation. Verify against WinUI ContextFlyout.
- P2 settings — consult [BindingExpression](https://github.com/dotnet/wpf/blob/2ca037562c207924e53cfcc99286e523d3694de3/src/Microsoft.DotNet.Wpf/src/PresentationFramework/System/Windows/Data/BindingExpression.cs) and [ControlTemplate](https://github.com/dotnet/wpf/blob/2ca037562c207924e53cfcc99286e523d3694de3/src/Microsoft.DotNet.Wpf/src/PresentationFramework/System/Windows/ControlTemplate.cs) when tracing stale values or missing template parts.

### Avalonia

- Selection and tests — [TabItem](https://github.com/AvaloniaUI/Avalonia/blob/c0fa5d45992c6276abd0a0ba4abe8f1ea6976548/src/Avalonia.Controls/TabItem.cs), [SelectingItemsControl](https://github.com/AvaloniaUI/Avalonia/blob/c0fa5d45992c6276abd0a0ba4abe8f1ea6976548/src/Avalonia.Controls/Primitives/SelectingItemsControl.cs), [TabControlTests](https://github.com/AvaloniaUI/Avalonia/blob/c0fa5d45992c6276abd0a0ba4abe8f1ea6976548/tests/Avalonia.Controls.UnitTests/TabControlTests.cs).
- Interaction — [FocusManager](https://github.com/AvaloniaUI/Avalonia/blob/c0fa5d45992c6276abd0a0ba4abe8f1ea6976548/src/Avalonia.Base/Input/FocusManager.cs), [Gestures](https://github.com/AvaloniaUI/Avalonia/blob/c0fa5d45992c6276abd0a0ba4abe8f1ea6976548/src/Avalonia.Base/Input/Gestures.cs), [ContextMenu](https://github.com/AvaloniaUI/Avalonia/blob/c0fa5d45992c6276abd0a0ba4abe8f1ea6976548/src/Avalonia.Controls/ContextMenu.cs), [Popup](https://github.com/AvaloniaUI/Avalonia/blob/c0fa5d45992c6276abd0a0ba4abe8f1ea6976548/src/Avalonia.Controls/Primitives/Popup.cs).

## Refreshing the audit

Run from the OpenTerminal root with the pinned Terminal checkout alongside it.

```sh
python3 -B phase3/scripts/harvest_terminal_xaml.py ../terminal --members research/nuget/microsoft.windows.sdk.contracts/10.0.26100.1/xaml-members.json --inventory /tmp/terminal-ui.json
```

Filter file paths to the four production directories above. Count only entries referencing those files. Compare ALL_SHORTCUT_ACTIONS and INTERNAL_SHORTCUT_ACTIONS against TerminalPage::_Handle methods. Recheck feature gates and add manual probes for new C++-only interactions.
