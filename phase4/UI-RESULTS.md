# Windows 11 UI results

[Checklist and capture instructions](UI-TODO.md) · [Action and control index](UI-SOURCES.md)

| Build | Green | Red | Untested |
| --- | ---: | ---: | ---: |
| UCRT64 package | 11 | 13 | 22 |
| Before middle-click fix | 43 | 1 | 2 |
| Before pointer capture fix | 44 | 1 | 1 |
| Before accessibility role fix | 45 | 1 | 0 |
| OpenTerminal build | 46 | 0 | 0 |
| Windows Terminal 1.25.3131.0 | 44 | 1 | 1 |

All 13 failures observed in the original package now pass. All 11 original passes still pass. The other 22 checks include the previously blocked Escape test and 21 new checks.

Both applications passed 44 of the same checks. The Windows Terminal run has 1 red and 1 untested.

The reference red is UI-26. With the temporary scratchpad binding, Microsoft’s stable build left Alpha in the shell. The pinned Terminal source enables that pane for Dev and Canary. UI-30 is untested on Microsoft because it requires a modified build. The OpenTerminal build passed both.

The profile editor on Microsoft required Tab to commit the name before Save. The shortcut conflict appeared in a flyout on Microsoft and a dialog on OpenTerminal. Both preserved the original shortcut after cancellation.

The suite used a disposable Windows 11 desktop, English Windows PowerShell 5.1 and displays at 96 and 144 DPI. Each status describes one assertion. A group can still have other acceptance criteria in the checklist.

The click test failed when tab activation was deliberately removed from the runtime. Keyboard selection still worked in that build. The normal runtime passed both paths.

UI Automation reported the expected Text role and TermControl class on both builds. A separate client saw selection and focused shell identity switch to the first tab and back to the second. Older captures without three focus samples count as untested.

The suite does not establish pixel-level equivalence or cover every public action. Settings layout, tab widths and menu styling still differ. Cross-window tab moves, full keyboard and screen-reader coverage, IME, high contrast and 200% scaling need further testing.

On the build before the accessibility fix, one profile capture stopped during window setup before sending test data. Its replacement used the same executable and DLL. All final OpenTerminal captures match both hashes, except the intentionally different DLL used for the mutation.

## Tab strip geometry

The [geometry check](README.md#tab-geometry) is independent of the earlier
46-check behavioral run. It used the same Windows 11 desktop at 96 DPI, a
maximized window, the default dark theme and one to three Windows PowerShell
tabs. Values are the additional width in pixels consumed by each new tab.

| Width mode | Earlier OpenTerminal | Windows Terminal 1.25.3131.0 | Tab strip update |
| --- | ---: | ---: | ---: |
| Equal | 190 | 240 | 240 |
| Title length | 190 | 188 | 188 |
| Compact | 190 | 66 | 66 |

The update moved from 0 to 3 passing modes. All 18 tab rectangles and 9
drag-bar rectangles matched. Separate comparisons also matched 16 samples
switching between Command Prompt and PowerShell, plus 16 renamed titles
and their two starting layouts. The active 16 × 16 icons matched for both
shells. Inactive icons, glyph antialiasing and the edges of the selected
background still show pixel differences.

The reference for the tab template is [WinUI 2.8.4](https://github.com/microsoft/microsoft-ui-xaml/blob/4aa80ad6d272241a6a603f85507063e9fb6bcf92/dev/TabView/TabView.xaml).
The variable font path follows the [XAML conversion from DIPs to points](https://github.com/microsoft/microsoft-ui-xaml/blob/188f602b27cdb47572b28c380e9c087b02e1ccee/dxaml/xcp/pal/win/inc/DWriteFontAndScriptServices.h).
The observed clipping rule is covered in the [layout tests](../phase3/layout/tests/wave4_test.cpp).

The focused interaction run for this build passed all 26 checks exercised
by the core, accessibility, drag, tabs, tab-targets, middle-close and
middle-away scenarios. The remaining 20 behavioral checks were not rerun.
The following table describes the earlier full run.

## Results by check

| Group | Check | Package | Current | Microsoft |
| --- | --- | --- | --- | --- |
| UI-01 | Click first tab restores first marker | Red | Green | Green |
| UI-01 | Click the inactive icon and type into that shell | Untested | Green | Green |
| UI-01 | Click inactive tab padding and type into that shell | Untested | Green | Green |
| UI-02 | Removing active tab restores previous shell | Green | Green | Green |
| UI-02 | Close inactive tab with its close button | Untested | Green | Green |
| UI-03 | Ctrl+Tab displays switcher | Red | Green | Green |
| UI-03 | Releasing Ctrl activates second tab | Red | Green | Green |
| UI-04 | Escape dismisses confirmation and returns to shell | Untested | Green | Green |
| UI-05 | Close-all question and Cancel visible | Red | Green | Green |
| UI-05 | Close all confirms and exits normally | Untested | Green | Green |
| UI-06 | Right pane receives echo right | Red | Green | Green |
| UI-07 | Split does not type D | Red | Green | Green |
| UI-08 | Closing a pane leaves one shell | Red | Green | Green |
| UI-09 | Right-click offers Rename tab | Red | Green | Green |
| UI-10 | Tab background follows keyboard selection | Red | Green | Green |
| UI-11 | Middle button keeps both tabs until release over the shell | Untested | Green | Green |
| UI-11 | Middle click closes only the inactive tab | Untested | Green | Green |
| UI-11 | Rename first tab to Alpha, duplicate and close duplicate | Untested | Green | Green |
| UI-12 | Drag Alpha after Beta and select Alpha | Untested | Green | Green |
| UI-13 | Dark menu background | Red | Green | Green |
| UI-14 | Command palette offers Clear buffer | Red | Green | Green |
| UI-14 | Filter and execute Duplicate tab with Enter | Untested | Green | Green |
| UI-14 | Filter and execute Duplicate tab with click | Untested | Green | Green |
| UI-15 | Request a multiline paste into a fresh prompt with warnings on and cancel | Untested | Green | Green |
| UI-16 | Split renders two shell banners | Green | Green | Green |
| UI-17 | Select a line containing café and copy to plain text | Untested | Green | Green |
| UI-18 | Ctrl+Shift+F shows Find | Red | Green | Green |
| UI-19 | Toggle fullscreen twice | Untested | Green | Green |
| UI-20 | Ctrl+comma opens settings | Green | Green | Green |
| UI-20 | Settings navigation includes Interaction | Red | Green | Green |
| UI-21 | Startup shows language and IME options | Green | Green | Green |
| UI-22 | Create a temporary profile named Trial, save and reopen Settings | Untested | Green | Green |
| UI-23 | Assign an existing shortcut to another action in the action editor | Untested | Green | Green |
| UI-24 | Inspect two tabs with UI Automation after selecting the second | Untested | Green | Green |
| UI-25 | Open a new window with Ctrl+Shift+N, then exit its only shell | Untested | Green | Green |
| UI-26 | With scratchpad enabled, open it and type Alpha | Untested | Green | Red |
| UI-27 | Toggle dark to light with a bound settings preview visible | Untested | Green | Green |
| UI-28 | Move window from 100% to 150% display and click the second tab | Untested | Green | Green |
| UI-29 | Launch and echo first | Green | Green | Green |
| UI-29 | Plus opens an independent shell | Green | Green | Green |
| UI-29 | Ctrl+Alt+1 shows first marker | Green | Green | Green |
| UI-29 | Profile menu offers CMD and settings | Green | Green | Green |
| UI-29 | Ctrl+Shift+2 launches CMD | Green | Green | Green |
| UI-29 | Ctrl+Shift+W returns to second shell | Green | Green | Green |
| UI-29 | Ctrl+Shift+T opens a fresh shell | Green | Green | Green |
| UI-30 | Compare the same click probe before and after deliberately disabling tab selection in a test build | Untested | Green | Untested |

## Build identities

OpenTerminal 3169fc04df35333569b923ca81dbafb77627a970 and Terminal 81e03b953ce82dfd0f999174067381fa570d2d64 with local changes in both working trees. The host includes the settings editor profile casts and existing changes to the host and TerminalControl. This is a local development build.

The original UCRT64 package was 0.1.0.r249.g3169fc0-1. Its earlier captures recorded only the executable hash.

SHA-256 digests

- UCRT64 package
  - WindowsTerminal.exe `b9cf4e04385d6606ba0446bd6f68ddc03644936883e4bbd2941ff16011e11f40`
- Before middle-click fix
  - WindowsTerminal.exe `4069a401b23779e2e98159481cf921f3644e33d00f20199888f47e679109f45f`
  - Microsoft.UI.Xaml.dll `eeebc08865fc87d1f16be8a35f87d6a8636c9a769d3576221f8cf3654674fd18`
  - DLL with tab activation removed `9343265a20d8364ebd9a502ee5a048521645ca026ebcea5bc7a45e3d3dd0ecd6`
- Before pointer capture fix
  - WindowsTerminal.exe `4069a401b23779e2e98159481cf921f3644e33d00f20199888f47e679109f45f`
  - Microsoft.UI.Xaml.dll `15bfa8f819e76b8b92ab90901cced05aab19671585c6e583d39083b78c8fb9fd`
  - DLL with tab activation removed `769302bb1d23cdbf18c1ef54eca98ef30bc898ae719ecea0b70b8cb154c3a0df`
- Before accessibility role fix
  - WindowsTerminal.exe `4069a401b23779e2e98159481cf921f3644e33d00f20199888f47e679109f45f`
  - Microsoft.UI.Xaml.dll `784b71a38df6bd3d34564d33afd0be6bb02e60e0b571060ef74514aab69dd975`
  - DLL with tab activation removed `5ed2de829fc3c4336a7b650360ea1767f8d7376686f75658020fd5c1b7cb6406`
- OpenTerminal build
  - WindowsTerminal.exe `4069a401b23779e2e98159481cf921f3644e33d00f20199888f47e679109f45f`
  - Microsoft.UI.Xaml.dll `f449534ba2e2dfd903b710db6be0e5a0315f7133cabd362d259ac522dbec7ef1`
  - DLL with tab activation removed `f164f3b26653c6095274cf0249c8b83e2cc7d1b30cf12dc82a3b283f566b3b19`
- Tab strip update
  - WindowsTerminal.exe `f618172f944e20c6a7c9da0d07fe0bf2e1ddd5fb099aca648aa13bf7791a1cf7`
  - Microsoft.UI.Xaml.dll `cd6a2d9fc4c9deec3089939ec1f8dad3e8be053906dae54bdf076f154e4061ba`
- Windows Terminal 1.25.3131.0
  - WindowsTerminal.exe `337c583db0b4b53c726a851933e3d3df86c09e0d4812d14d68ad703e81293fc9`
  - Microsoft.UI.Xaml.dll `8b92de46c8950ced663e970a3352d3930ff3c978f3c73770935b5316cf6ca5ad`
