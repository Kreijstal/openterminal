# Terminal UI source index

Companion to [the UI checklist](UI-TODO.md). The [action list](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalSettingsModel/AllShortcutActions.h) and [handler file](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp) are pinned to Terminal `81e03b953ce82dfd0f999174067381fa570d2d64`. All 92 public actions and the internal SaveSnippet have named handlers. Links locate the implementation. Use the [Windows results](UI-RESULTS.md) to check observed behavior.

## Action handlers

### Tabs and menus

[OpenNewTabDropdown](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L57), [DuplicateTab](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L64), [NewTab](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L459), [CloseTab](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L71), [NextTab](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L155), [PrevTab](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L166), [SwitchToTab](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L480), [SetTabColor](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L682), [OpenTabColorPicker](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L706), [RenameTab](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L721), [OpenTabRenamer](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L745), [CloseOtherTabs](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L769), [CloseTabsAfter](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L808), [TabSearch](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L844), [MoveTab](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L855), [RestoreLastClosed](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L103)

### Panes and connections

[ClosePane](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L96), [SplitPane](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L268), [ToggleSplitOrientation](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L296), [TogglePaneZoom](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L303), [ResizePane](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L490), [MoveFocus](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L508), [MovePane](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L228), [SwapPane](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L529), [TogglePaneReadOnly](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L320), [EnablePaneReadOnly](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L331), [DisablePaneReadOnly](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L342), [FocusPane](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1137), [CloseOtherPanes](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L194), [RestartConnection](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1550), [ToggleBroadcastInput](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1540)

### Windows and workspaces

[CloseWindow](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L119), [ToggleFocusMode](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L600), [ToggleFullscreen](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L617), [ToggleAlwaysOnTop](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L644), [SetFocusMode](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L607), [SetFullScreen](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L624), [SetMaximized](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L634), [NewWindow](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L908), [IdentifyWindow](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L970), [IdentifyWindows](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L954), [RenameWindow](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L977), [OpenWindowRenamer](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L992), [GlobalSummon](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1118), [QuakeMode](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1127), [OpenSystemMenu](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1164), [Quit](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L126), [OpenWorkspace](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1608), [Workspaces](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1628)

### Text, clipboard and selection

[CopyText](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L547), [PasteText](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L452), [SendInput](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L177), [SelectAll](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1242), [SelectCommand](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1359), [SelectOutput](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1373), [MarkMode](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1388), [ToggleBlockSelection](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1398), [SwitchSelectionEndpoint](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1408), [ColorSelection](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1515), [ExpandSelectionToWord](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1530), [ShowContextMenu](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1563)

### History and navigation

[ScrollUp](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L133), [ScrollDown](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L144), [ScrollUpPage](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L353), [ScrollDownPage](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L360), [ScrollToTop](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L367), [ScrollToBottom](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L374), [ScrollToMark](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L381), [AddMark](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L392), [ClearMark](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L413), [ClearAllMarks](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L421), [Find](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L571), [FindMatch](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L430), [SearchForText](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1068), [DisplayWorkingDirectory](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1058), [ExportBuffer](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1171), [ClearBuffer](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1195), [OpenCWD](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1108)

### Appearance and settings

[AdjustFontSize](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L559), [ResetFontSize](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L582), [ToggleShaderEffects](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L591), [OpenSettings](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L442), [SetColorScheme](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L664), [AdjustOpacity](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1227), [OpenAbout](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1591)

### Commands and optional features

[ExecuteCommandline](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L755), [ToggleCommandPalette](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L651), [MultipleActions](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1210), [Suggestions](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1418), [QuickFix](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1598), [OpenScratchpad](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1573), [SaveSnippet](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L1252), [BreakIntoDebugger](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AppActionHandlers.cpp#L865)

## Production markup

The counts include property elements. Event entries are distinct type and event pairs in markup. Runtime subscriptions in C++ require separate testing.

| File | Elements | Declared events |
|---|---:|---|
| [TerminalApp/AboutDialog.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/AboutDialog.xaml) | 22 | ContentDialog.PrimaryButtonClick, HyperlinkButton.Click |
| [TerminalApp/App.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/App.xaml) | 75 | — |
| [TerminalApp/ColorPickupFlyout.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/ColorPickupFlyout.xaml) | 38 | Button.Click, ColorPicker.ColorChanged, ToggleButton.Click |
| [TerminalApp/CommandPalette.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/CommandPalette.xaml) | 93 | Button.Click, Grid.PointerPressed, ListView.ChoosingItemContainer, ListView.ContainerContentChanging, ListView.ItemClick, ListView.SelectionChanged, TextBox.TextChanged, UserControl.LostFocus, UserControl.PointerPressed, UserControl.PreviewKeyDown, UserControl.PreviewKeyUp |
| [TerminalApp/HighlightedTextControlStyle.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/HighlightedTextControlStyle.xaml) | 6 | — |
| [TerminalApp/MarkdownPaneContent.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/MarkdownPaneContent.xaml) | 42 | Button.Tapped |
| [TerminalApp/MinMaxCloseControl.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/MinMaxCloseControl.xaml) | 168 | Button.Click |
| [TerminalApp/SnippetsPaneContent.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/SnippetsPaneContent.xaml) | 93 | Button.Click, TextBox.TextChanged, TreeView.ItemInvoked, TreeViewItem.KeyUp |
| [TerminalApp/SuggestionsControl.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/SuggestionsControl.xaml) | 54 | Button.Click, Grid.PointerPressed, ListView.ChoosingItemContainer, ListView.ContainerContentChanging, ListView.ItemClick, ListView.SelectionChanged, TextBox.TextChanged, UserControl.LostFocus, UserControl.PointerPressed, UserControl.PreviewKeyDown, UserControl.PreviewKeyUp |
| [TerminalApp/TabHeaderControl.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/TabHeaderControl.xaml) | 12 | TextBox.LostFocus |
| [TerminalApp/TabRowControl.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/TabRowControl.xaml) | 50 | SplitButton.Click, SplitButton.DragOver, SplitButton.Drop |
| [TerminalApp/TerminalPage.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/TerminalPage.xaml) | 65 | Button.Click, CommandPalette.PreviewKeyDown, SuggestionsControl.PreviewKeyDown, TabRowControl.KeyUp, TextBox.KeyDown, TextBox.KeyUp |
| [TerminalApp/TitlebarControl.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalApp/TitlebarControl.xaml) | 9 | Border.DoubleTapped, Grid.SizeChanged |
| [TerminalControl/SearchBoxControl.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalControl/SearchBoxControl.xaml) | 91 | Button.Click, StackPanel.PointerPressed, StackPanel.PointerReleased, TextBox.KeyDown, TextBox.TextChanged, ToggleButton.Click |
| [TerminalControl/TermControl.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalControl/TermControl.xaml) | 422 | AppBarButton.Click, Button.Click, Button.PointerEntered, Button.PointerExited, Grid.PointerExited, Grid.PointerMoved, Grid.PointerPressed, Grid.PointerReleased, ScrollBar.PointerPressed, ScrollBar.PointerReleased, ScrollBar.ValueChanged, SearchBoxControl.Closed, SwapChainPanel.CompositionScaleChanged, SwapChainPanel.SizeChanged, UserControl.CharacterReceived, UserControl.DragOver, UserControl.Drop, UserControl.GotFocus, UserControl.KeyUp, UserControl.LostFocus, UserControl.PointerWheelChanged, UserControl.PreviewKeyDown, UserControl.Tapped |
| [TerminalSettingsEditor/Actions.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalSettingsEditor/Actions.xaml) | 87 | — |
| [TerminalSettingsEditor/AddProfile.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalSettingsEditor/AddProfile.xaml) | 29 | Button.Click, ComboBox.SelectionChanged |
| [TerminalSettingsEditor/Appearances.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalSettingsEditor/Appearances.xaml) | 218 | AutoSuggestBox.GotFocus, AutoSuggestBox.LostFocus, AutoSuggestBox.QuerySubmitted, AutoSuggestBox.TextChanged, Button.Click, ToggleButton.Click |
| [TerminalSettingsEditor/ColorSchemes.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalSettingsEditor/ColorSchemes.xaml) | 63 | Button.Click, ListView.PreviewKeyDown |
| [TerminalSettingsEditor/CommonResources.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalSettingsEditor/CommonResources.xaml) | 517 | — |
| [TerminalSettingsEditor/Compatibility.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalSettingsEditor/Compatibility.xaml) | 32 | Button.Click |
| [TerminalSettingsEditor/EditAction.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalSettingsEditor/EditAction.xaml) | 264 | AutoSuggestBox.GotFocus, AutoSuggestBox.LostFocus, AutoSuggestBox.QuerySubmitted, AutoSuggestBox.TextChanged |
| [TerminalSettingsEditor/EditColorScheme.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalSettingsEditor/EditColorScheme.xaml) | 141 | Button.Click, ColorPicker.ColorChanged, TextBox.PreviewKeyDown |
| [TerminalSettingsEditor/Extensions.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalSettingsEditor/Extensions.xaml) | 173 | Button.Click |
| [TerminalSettingsEditor/GlobalAppearance.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalSettingsEditor/GlobalAppearance.xaml) | 41 | — |
| [TerminalSettingsEditor/IconPicker.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalSettingsEditor/IconPicker.xaml) | 26 | AutoSuggestBox.GotFocus, AutoSuggestBox.QuerySubmitted, AutoSuggestBox.TextChanged, Button.Click |
| [TerminalSettingsEditor/Interaction.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalSettingsEditor/Interaction.xaml) | 45 | — |
| [TerminalSettingsEditor/KeyChordListener.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalSettingsEditor/KeyChordListener.xaml) | 2 | TextBox.PreviewKeyDown |
| [TerminalSettingsEditor/Launch.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalSettingsEditor/Launch.xaml) | 93 | — |
| [TerminalSettingsEditor/MainPage.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalSettingsEditor/MainPage.xaml) | 93 | AutoSuggestBox.QuerySubmitted, AutoSuggestBox.SuggestionChosen, AutoSuggestBox.TextChanged, Button.Click, NavigationView.ItemInvoked, NavigationView.Loaded, NavigationView.PaneClosed, NavigationView.PaneOpened |
| [TerminalSettingsEditor/NewTabMenu.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalSettingsEditor/NewTabMenu.xaml) | 202 | Button.Click, ContentDialog.Opened, ContentDialog.PrimaryButtonClick, TextBox.KeyDown, TextBox.TextChanged |
| [TerminalSettingsEditor/NullableColorPicker.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalSettingsEditor/NullableColorPicker.xaml) | 54 | Flyout.Closing, Flyout.Opening, ToggleButton.Click, ToggleButton.DataContextChanged, ToggleButton.Loaded, ToggleButton.Unloaded |
| [TerminalSettingsEditor/Profiles_Advanced.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalSettingsEditor/Profiles_Advanced.xaml) | 73 | Button.Click |
| [TerminalSettingsEditor/Profiles_Appearance.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalSettingsEditor/Profiles_Appearance.xaml) | 69 | Button.Click |
| [TerminalSettingsEditor/Profiles_Base.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalSettingsEditor/Profiles_Base.xaml) | 53 | Button.Click |
| [TerminalSettingsEditor/Profiles_Base_Orphaned.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalSettingsEditor/Profiles_Base_Orphaned.xaml) | 19 | Button.Click |
| [TerminalSettingsEditor/Profiles_Terminal.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalSettingsEditor/Profiles_Terminal.xaml) | 25 | — |
| [TerminalSettingsEditor/Rendering.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalSettingsEditor/Rendering.xaml) | 14 | — |
| [TerminalSettingsEditor/SettingContainerStyle.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/TerminalSettingsEditor/SettingContainerStyle.xaml) | 241 | — |
| [UIMarkdown/CodeBlock.xaml](https://github.com/Kreijstal/terminal/blob/81e03b953ce82dfd0f999174067381fa570d2d64/src/cascadia/UIMarkdown/CodeBlock.xaml) | 87 | Button.Tapped |

## Element and property tags (204)

- `AdaptiveTrigger` — NewTabMenu, NullableColorPicker
- `AddDeleteThemeTransition` — App
- `AppBarButton` — TermControl
- `AppBarButton.Icon` — TermControl
- `Application` — App
- `Application.Resources` — App
- `AutoSuggestBox` — Appearances, EditAction, IconPicker, MainPage
- `AutoSuggestBox.ItemTemplate` — IconPicker, MainPage
- `BackgroundSizing` — SearchBoxControl
- `Border` — App, CommandPalette, MinMaxCloseControl, SnippetsPaneContent, SuggestionsControl, TabRowControl, TitlebarControl, TermControl, Actions, AddProfile, Appearances, ColorSchemes, CommonResources, EditAction, EditColorScheme, Extensions, NewTabMenu, NullableColorPicker, Profiles_Appearance, Profiles_Base, CodeBlock
- `Border.RenderTransform` — CommonResources
- `BrushTransition` — CommonResources
- `Button` — ColorPickupFlyout, CommandPalette, MarkdownPaneContent, MinMaxCloseControl, SnippetsPaneContent, SuggestionsControl, TabRowControl, TerminalPage, SearchBoxControl, TermControl, Actions, AddProfile, Appearances, ColorSchemes, Compatibility, EditAction, EditColorScheme, Extensions, IconPicker, MainPage, NewTabMenu, NullableColorPicker, Profiles_Advanced, Profiles_Appearance, Profiles_Base, Profiles_Base_Orphaned, SettingContainerStyle, CodeBlock
- `Button.Content` — SnippetsPaneContent, TabRowControl, TermControl, Actions, AddProfile, EditAction, EditColorScheme, NewTabMenu, Profiles_Appearance, Profiles_Base, Profiles_Base_Orphaned
- `Button.Flyout` — TabRowControl, TermControl, Compatibility, EditAction, EditColorScheme, NullableColorPicker, Profiles_Base
- `Button.Resources` — MinMaxCloseControl, SnippetsPaneContent, CodeBlock
- `Canvas` — TermControl
- `CheckBox` — TerminalPage, Appearances, EditAction, Launch, Profiles_Advanced, Profiles_Base
- `Color` — MarkdownPaneContent, MinMaxCloseControl, SnippetsPaneContent, CommonResources, MainPage, CodeBlock
- `ColorAnimation` — MinMaxCloseControl
- `ColorAnimationUsingKeyFrames` — CommonResources
- `ColumnDefinition` — CommandPalette, MarkdownPaneContent, SnippetsPaneContent, SuggestionsControl, TitlebarControl, TermControl, Actions, AddProfile, Appearances, ColorSchemes, CommonResources, EditAction, EditColorScheme, Extensions, IconPicker, Launch, MainPage, NewTabMenu, NullableColorPicker, Profiles_Advanced, Profiles_Appearance, SettingContainerStyle, CodeBlock
- `ComboBox` — AddProfile, Appearances, Compatibility, EditAction, GlobalAppearance, IconPicker, Interaction, Launch, NewTabMenu, Profiles_Advanced, Profiles_Appearance, Rendering
- `ComboBox.ItemTemplate` — AddProfile, Appearances, GlobalAppearance, IconPicker, Launch, NewTabMenu
- `CompositeTransform` — CommonResources
- `ContentControl` — Appearances, ColorSchemes, EditColorScheme, Extensions, NewTabMenu, NullableColorPicker, Profiles_Base
- `ContentDialog` — AboutDialog, TerminalPage, NewTabMenu
- `ContentPresenter` — CommandPalette, SuggestionsControl, TabRowControl, TitlebarControl, CommonResources, EditAction, Extensions, MainPage, NewTabMenu, NullableColorPicker, SettingContainerStyle
- `ContentPresenter.BackgroundTransition` — CommonResources
- `ContentThemeTransition` — App
- `ControlTemplate` — App, HighlightedTextControlStyle, MinMaxCloseControl, SnippetsPaneContent, TermControl, CommonResources, EditAction, NewTabMenu, Profiles_Appearance, SettingContainerStyle, CodeBlock
- `DataTemplate` — CommandPalette, SnippetsPaneContent, SuggestionsControl, Actions, AddProfile, Appearances, ColorSchemes, CommonResources, Compatibility, EditAction, EditColorScheme, Extensions, GlobalAppearance, IconPicker, Interaction, Launch, MainPage, NewTabMenu, NullableColorPicker, Profiles_Advanced, Profiles_Appearance, Rendering, SettingContainerStyle
- `DiscreteDoubleKeyFrame` — TermControl
- `DiscreteObjectKeyFrame` — App, TermControl, CommonResources, EditAction
- `DiscreteObjectKeyFrame.Value` — TermControl, CommonResources
- `DoubleAnimation` — SearchBoxControl, TermControl, CommonResources
- `DoubleAnimationUsingKeyFrames` — TermControl, CommonResources
- `DrillInNavigationTransitionInfo` — MainPage
- `Duration` — SearchBoxControl
- `Ellipse` — CommandPalette
- `ExponentialEase` — SearchBoxControl
- `Flyout` — ColorPickupFlyout, Compatibility, EditAction, EditColorScheme, NullableColorPicker, Profiles_Base
- `Flyout.FlyoutPresenterStyle` — ColorPickupFlyout
- `FontIcon` — CommandPalette, MarkdownPaneContent, MinMaxCloseControl, SnippetsPaneContent, SuggestionsControl, TabHeaderControl, TabRowControl, SearchBoxControl, TermControl, Actions, AddProfile, Appearances, ColorSchemes, CommonResources, EditAction, EditColorScheme, Extensions, MainPage, NewTabMenu, Profiles_Advanced, Profiles_Appearance, Profiles_Base, Profiles_Base_Orphaned, SettingContainerStyle, CodeBlock
- `FontIcon.RenderTransform` — TermControl, Appearances
- `FontWeight` — MainPage, SettingContainerStyle
- `Frame` — MainPage
- `Frame.ContentTransitions` — MainPage
- `Grid` — App, ColorPickupFlyout, CommandPalette, MarkdownPaneContent, SnippetsPaneContent, SuggestionsControl, TabRowControl, TerminalPage, TitlebarControl, TermControl, Actions, AddProfile, Appearances, ColorSchemes, CommonResources, EditAction, EditColorScheme, Extensions, IconPicker, Launch, MainPage, NewTabMenu, NullableColorPicker, Profiles_Advanced, Profiles_Appearance, Profiles_Base, Profiles_Terminal, SettingContainerStyle, CodeBlock
- `Grid.Background` — TerminalPage
- `Grid.ColumnDefinitions` — CommandPalette, MarkdownPaneContent, SnippetsPaneContent, SuggestionsControl, TitlebarControl, TermControl, Actions, AddProfile, Appearances, ColorSchemes, CommonResources, EditAction, EditColorScheme, Extensions, IconPicker, Launch, MainPage, NewTabMenu, NullableColorPicker, Profiles_Advanced, Profiles_Appearance, SettingContainerStyle, CodeBlock
- `Grid.Lights` — TermControl
- `Grid.RenderTransform` — CommonResources
- `Grid.Resources` — TermControl, Appearances
- `Grid.RowDefinitions` — CommandPalette, MarkdownPaneContent, SnippetsPaneContent, SuggestionsControl, TerminalPage, TermControl, Appearances, ColorSchemes, CommonResources, EditAction, EditColorScheme, Extensions, Launch, MainPage, NewTabMenu, Profiles_Advanced, Profiles_Appearance, Profiles_Base, Profiles_Terminal
- `GridLength` — EditAction
- `Hyperlink` — MainPage
- `HyperlinkButton` — AboutDialog, Actions, Extensions, NewTabMenu
- `IconSourceElement` — AddProfile, Extensions, IconPicker, Launch, NewTabMenu
- `Image` — TermControl
- `ImageBrush` — TerminalPage
- `ItemsControl` — EditAction, Extensions, Profiles_Advanced
- `ItemsControl.ItemTemplate` — Profiles_Advanced
- `ItemsControl.ItemsPanel` — Profiles_Advanced
- `ItemsPanelTemplate` — Profiles_Advanced
- `LineBreak` — AboutDialog, SnippetsPaneContent, TabRowControl, TerminalPage, TermControl
- `LinearColorKeyFrame` — CommonResources
- `LinearDoubleKeyFrame` — CommonResources
- `ListView` — CommandPalette, SuggestionsControl, Actions, Appearances, ColorSchemes, EditAction, NewTabMenu
- `ListView.Footer` — EditAction
- `ListView.ItemTemplate` — ColorSchemes
- `ListView.Resources` — ColorSchemes
- `ListViewItem` — CommandPalette, SuggestionsControl, Actions, EditAction
- `MenuFlyout` — TabRowControl, TermControl, Appearances
- `NavigationThemeTransition` — MainPage
- `NavigationThemeTransition.DefaultNavigationTransitionInfo` — MainPage
- `ObjectAnimationUsingKeyFrames` — App, TermControl, CommonResources, EditAction
- `Page` — TerminalPage, Actions, AddProfile, ColorSchemes, Compatibility, EditAction, EditColorScheme, Extensions, GlobalAppearance, Interaction, Launch, MainPage, NewTabMenu, Profiles_Advanced, Profiles_Appearance, Profiles_Base, Profiles_Base_Orphaned, Profiles_Terminal, Rendering
- `Page.Resources` — Actions, AddProfile, ColorSchemes, Compatibility, EditAction, EditColorScheme, Extensions, GlobalAppearance, Interaction, Launch, MainPage, NewTabMenu, Profiles_Advanced, Profiles_Appearance, Profiles_Base, Profiles_Base_Orphaned, Profiles_Terminal, Rendering
- `Path` — TermControl
- `PathIcon` — SearchBoxControl
- `Rectangle` — TermControl, CommonResources
- `Rectangle.RenderTransform` — CommonResources
- `RectangleGeometry` — SearchBoxControl
- `ReorderThemeTransition` — App
- `RepeatButton` — TermControl
- `RepositionThemeAnimation` — CommonResources
- `ResourceDictionary` — App, CommandPalette, HighlightedTextControlStyle, MarkdownPaneContent, MinMaxCloseControl, SnippetsPaneContent, SuggestionsControl, TabRowControl, SearchBoxControl, Actions, AddProfile, Appearances, ColorSchemes, CommonResources, Compatibility, EditAction, EditColorScheme, Extensions, GlobalAppearance, IconPicker, Interaction, Launch, MainPage, NewTabMenu, NullableColorPicker, Profiles_Advanced, Profiles_Appearance, Profiles_Base, Profiles_Base_Orphaned, Profiles_Terminal, Rendering, SettingContainerStyle, CodeBlock
- `ResourceDictionary.MergedDictionaries` — App, Actions, AddProfile, Appearances, ColorSchemes, CommonResources, Compatibility, EditAction, EditColorScheme, Extensions, GlobalAppearance, IconPicker, Interaction, Launch, MainPage, NewTabMenu, NullableColorPicker, Profiles_Advanced, Profiles_Appearance, Profiles_Base, Profiles_Base_Orphaned, Profiles_Terminal, Rendering
- `ResourceDictionary.ThemeDictionaries` — App, MarkdownPaneContent, MinMaxCloseControl, SnippetsPaneContent, TabRowControl, SearchBoxControl, Actions, CommonResources, EditAction, MainPage, SettingContainerStyle, CodeBlock
- `RotateTransform` — Appearances
- `RowDefinition` — CommandPalette, MarkdownPaneContent, SnippetsPaneContent, SuggestionsControl, TerminalPage, TermControl, Appearances, ColorSchemes, CommonResources, EditAction, EditColorScheme, Extensions, Launch, MainPage, NewTabMenu, Profiles_Advanced, Profiles_Appearance, Profiles_Base, Profiles_Terminal
- `Run` — AboutDialog, MinMaxCloseControl, SnippetsPaneContent, TabRowControl, TerminalPage, TermControl, MainPage
- `ScaleTransform` — TermControl
- `ScrollBar` — TermControl
- `ScrollViewer` — CommandPalette, MarkdownPaneContent, SuggestionsControl, TerminalPage, Extensions, MainPage, NewTabMenu, CodeBlock
- `Setter` — App, ColorPickupFlyout, CommandPalette, HighlightedTextControlStyle, MinMaxCloseControl, SnippetsPaneContent, SearchBoxControl, TermControl, Actions, Appearances, ColorSchemes, CommonResources, EditAction, EditColorScheme, Extensions, Launch, NewTabMenu, NullableColorPicker, Profiles_Appearance, SettingContainerStyle, CodeBlock
- `Setter.Value` — App, HighlightedTextControlStyle, MinMaxCloseControl, SnippetsPaneContent, TermControl, CommonResources, EditAction, NewTabMenu, Profiles_Appearance, SettingContainerStyle, CodeBlock
- `Slider` — Appearances, Profiles_Appearance
- `SolidColorBrush` — App, MinMaxCloseControl, SnippetsPaneContent, Actions, ColorSchemes, CommonResources, MainPage, SettingContainerStyle, CodeBlock
- `SplineDoubleKeyFrame` — TermControl, CommonResources
- `StackPanel` — AboutDialog, ColorPickupFlyout, CommandPalette, MarkdownPaneContent, MinMaxCloseControl, SuggestionsControl, TabHeaderControl, TabRowControl, TerminalPage, SearchBoxControl, TermControl, Actions, AddProfile, Appearances, ColorSchemes, Compatibility, EditAction, EditColorScheme, Extensions, GlobalAppearance, Interaction, Launch, MainPage, NewTabMenu, NullableColorPicker, Profiles_Advanced, Profiles_Appearance, Profiles_Base, Profiles_Base_Orphaned, Profiles_Terminal, Rendering, SettingContainerStyle
- `StackPanel.RenderTransform` — SearchBoxControl
- `StackPanel.Resources` — MinMaxCloseControl
- `StaticResource` — App, MarkdownPaneContent, MinMaxCloseControl, SnippetsPaneContent, TabRowControl, SearchBoxControl, MainPage, SettingContainerStyle, CodeBlock
- `Storyboard` — App, MinMaxCloseControl, SearchBoxControl, TermControl, CommonResources, EditAction
- `Style` — App, ColorPickupFlyout, CommandPalette, HighlightedTextControlStyle, MinMaxCloseControl, SnippetsPaneContent, SearchBoxControl, TermControl, Actions, Appearances, ColorSchemes, CommonResources, EditAction, EditColorScheme, Extensions, Launch, NewTabMenu, Profiles_Appearance, SettingContainerStyle, CodeBlock
- `SwapChainPanel` — TermControl
- `TextBlock` — AboutDialog, CommandPalette, HighlightedTextControlStyle, MinMaxCloseControl, SnippetsPaneContent, SuggestionsControl, TabHeaderControl, TabRowControl, TerminalPage, SearchBoxControl, TermControl, Actions, AddProfile, Appearances, ColorSchemes, CommonResources, Compatibility, EditAction, EditColorScheme, Extensions, GlobalAppearance, IconPicker, Interaction, Launch, MainPage, NewTabMenu, NullableColorPicker, Profiles_Advanced, Profiles_Appearance, Profiles_Base, Profiles_Base_Orphaned, Profiles_Terminal, Rendering, SettingContainerStyle, CodeBlock
- `TextBlock.ContextFlyout` — AboutDialog, SuggestionsControl, TerminalPage, TermControl, CodeBlock
- `TextBox` — CommandPalette, MarkdownPaneContent, SnippetsPaneContent, SuggestionsControl, TabHeaderControl, TerminalPage, SearchBoxControl, Appearances, EditAction, EditColorScheme, IconPicker, Interaction, KeyChordListener, NewTabMenu, Profiles_Advanced, Profiles_Appearance, Profiles_Base, Profiles_Terminal
- `TextBox.ContextFlyout` — CommandPalette, MarkdownPaneContent, SnippetsPaneContent, SuggestionsControl, TabHeaderControl, TerminalPage, SearchBoxControl
- `ThemeShadow` — App
- `Thickness` — App, CommonResources, MainPage, SettingContainerStyle
- `Thumb` — TermControl, CommonResources
- `Thumb.RenderTransform` — TermControl
- `Thumb.Template` — CommonResources
- `ToggleButton` — ColorPickupFlyout, SearchBoxControl, Appearances, NullableColorPicker
- `ToggleButton.Content` — Appearances
- `ToggleButton.Tag` — Appearances
- `ToggleSwitch` — Appearances, Compatibility, EditAction, Extensions, GlobalAppearance, Interaction, Launch, NewTabMenu, Profiles_Advanced, Profiles_Appearance, Profiles_Base, Profiles_Terminal, Rendering
- `ToolTip` — MinMaxCloseControl, TabRowControl, TermControl
- `ToolTipService.ToolTip` — MinMaxCloseControl, TabRowControl, TermControl, MainPage
- `TransitionCollection` — App, MainPage
- `TranslateTransform` — SearchBoxControl, TermControl, CommonResources
- `UserControl` — CommandPalette, MarkdownPaneContent, SnippetsPaneContent, SuggestionsControl, TabHeaderControl, SearchBoxControl, TermControl, Appearances, IconPicker, KeyChordListener, NullableColorPicker, CodeBlock
- `UserControl.Clip` — SearchBoxControl
- `UserControl.Resources` — CommandPalette, MarkdownPaneContent, SnippetsPaneContent, SuggestionsControl, SearchBoxControl, TermControl, Appearances, IconPicker, NullableColorPicker, CodeBlock
- `VariableSizedWrapGrid` — ColorPickupFlyout, NullableColorPicker
- `VariableSizedWrapGrid.Resources` — ColorPickupFlyout
- `Viewbox` — MinMaxCloseControl, SnippetsPaneContent, CodeBlock
- `Visibility` — TermControl
- `VisualState` — App, MinMaxCloseControl, SnippetsPaneContent, SearchBoxControl, TermControl, CommonResources, EditAction, NewTabMenu, NullableColorPicker, CodeBlock
- `VisualState.Setters` — MinMaxCloseControl, SnippetsPaneContent, SearchBoxControl, TermControl, CommonResources, NewTabMenu, NullableColorPicker, CodeBlock
- `VisualState.StateTriggers` — NewTabMenu, NullableColorPicker
- `VisualStateGroup` — App, MinMaxCloseControl, SnippetsPaneContent, SearchBoxControl, TermControl, CommonResources, EditAction, NewTabMenu, NullableColorPicker, CodeBlock
- `VisualStateGroup.Transitions` — MinMaxCloseControl, TermControl, CommonResources
- `VisualStateManager.CustomVisualStateManager` — TermControl
- `VisualStateManager.VisualStateGroups` — App, MinMaxCloseControl, SnippetsPaneContent, SearchBoxControl, TermControl, CommonResources, EditAction, NewTabMenu, NullableColorPicker, CodeBlock
- `VisualTransition` — MinMaxCloseControl, TermControl, CommonResources
- `http://schemas.microsoft.com/winfx/2006/xaml#Boolean` — CommonResources
- `http://schemas.microsoft.com/winfx/2006/xaml#Double` — MinMaxCloseControl, TabRowControl, TermControl, CommonResources, EditAction, MainPage, SettingContainerStyle
- `http://schemas.microsoft.com/winfx/2006/xaml#Int32` — Appearances, EditAction
- `http://schemas.microsoft.com/winfx/2006/xaml#String` — MinMaxCloseControl, TermControl, SettingContainerStyle
- `using:Microsoft.Terminal.Control#ScrollBarVisualStateManager` — TermControl
- `using:Microsoft.Terminal.Control#SearchBoxControl` — TermControl
- `using:Microsoft.Terminal.Control#VisualBellLight` — TermControl
- `using:Microsoft.Terminal.Settings.Editor#Appearances` — Profiles_Appearance
- `using:Microsoft.Terminal.Settings.Editor#ArgsTemplateSelectors` — EditAction
- `using:Microsoft.Terminal.Settings.Editor#ColorToBrushConverter` — CommonResources
- `using:Microsoft.Terminal.Settings.Editor#ColorToStringConverter` — CommonResources
- `using:Microsoft.Terminal.Settings.Editor#ExtensionPackageTemplateSelector` — Extensions
- `using:Microsoft.Terminal.Settings.Editor#IconPicker` — NewTabMenu, Profiles_Base
- `using:Microsoft.Terminal.Settings.Editor#KeyChordListener` — EditAction
- `using:Microsoft.Terminal.Settings.Editor#NewTabMenuEntryTemplateSelector` — NewTabMenu
- `using:Microsoft.Terminal.Settings.Editor#NullableColorPicker` — Appearances, EditAction, Profiles_Base
- `using:Microsoft.Terminal.Settings.Editor#SettingContainer` — AddProfile, Appearances, Compatibility, EditColorScheme, Extensions, GlobalAppearance, Interaction, Launch, NewTabMenu, Profiles_Advanced, Profiles_Appearance, Profiles_Base, Profiles_Base_Orphaned, Profiles_Terminal, Rendering
- `using:Microsoft.Terminal.Settings.Editor#SettingContainer.Content` — Appearances, NewTabMenu, Profiles_Base, Profiles_Base_Orphaned
- `using:Microsoft.Terminal.Settings.Editor#SettingContainer.CurrentValue` — Appearances, NewTabMenu, Profiles_Base
- `using:Microsoft.Terminal.UI#TextMenuFlyout` — AboutDialog, CommandPalette, MarkdownPaneContent, SnippetsPaneContent, SuggestionsControl, TabHeaderControl, TerminalPage, SearchBoxControl, TermControl, CommonResources, CodeBlock
- `using:Microsoft.UI.Xaml.Controls#BreadcrumbBar` — MainPage
- `using:Microsoft.UI.Xaml.Controls#BreadcrumbBar.ItemTemplate` — MainPage
- `using:Microsoft.UI.Xaml.Controls#BreadcrumbBar.Resources` — MainPage
- `using:Microsoft.UI.Xaml.Controls#ColorPicker` — ColorPickupFlyout, EditColorScheme, NullableColorPicker
- `using:Microsoft.UI.Xaml.Controls#CommandBarFlyout` — TermControl
- `using:Microsoft.UI.Xaml.Controls#CommandBarFlyout.SecondaryCommands` — TermControl
- `using:Microsoft.UI.Xaml.Controls#DropDownButton` — Appearances
- `using:Microsoft.UI.Xaml.Controls#DropDownButton.Content` — Appearances
- `using:Microsoft.UI.Xaml.Controls#DropDownButton.Flyout` — Appearances
- `using:Microsoft.UI.Xaml.Controls#Expander` — Extensions, SettingContainerStyle
- `using:Microsoft.UI.Xaml.Controls#Expander.Content` — Extensions
- `using:Microsoft.UI.Xaml.Controls#Expander.Header` — Extensions, SettingContainerStyle
- `using:Microsoft.UI.Xaml.Controls#InfoBadge` — MainPage
- `using:Microsoft.UI.Xaml.Controls#InfoBar` — TerminalPage
- `using:Microsoft.UI.Xaml.Controls#InfoBar.ActionButton` — TerminalPage
- `using:Microsoft.UI.Xaml.Controls#NavigationView` — MainPage
- `using:Microsoft.UI.Xaml.Controls#NavigationView.AutoSuggestBox` — MainPage
- `using:Microsoft.UI.Xaml.Controls#NavigationView.FooterMenuItems` — MainPage
- `using:Microsoft.UI.Xaml.Controls#NavigationView.Header` — MainPage
- `using:Microsoft.UI.Xaml.Controls#NavigationView.MenuItems` — MainPage
- `using:Microsoft.UI.Xaml.Controls#NavigationView.Resources` — MainPage
- `using:Microsoft.UI.Xaml.Controls#NavigationViewItem` — MainPage
- `using:Microsoft.UI.Xaml.Controls#NavigationViewItem.InfoBadge` — MainPage
- `using:Microsoft.UI.Xaml.Controls#NavigationViewItemHeader` — MainPage
- `using:Microsoft.UI.Xaml.Controls#NumberBox` — Appearances, EditAction, Launch, Profiles_Advanced, Profiles_Appearance
- `using:Microsoft.UI.Xaml.Controls#ProgressRing` — AboutDialog, CommandPalette, TabHeaderControl, CodeBlock
- `using:Microsoft.UI.Xaml.Controls#SplitButton` — TabRowControl
- `using:Microsoft.UI.Xaml.Controls#SplitButton.Resources` — TabRowControl
- `using:Microsoft.UI.Xaml.Controls#TabView` — TabRowControl
- `using:Microsoft.UI.Xaml.Controls#TabView.TabStripFooter` — TabRowControl
- `using:Microsoft.UI.Xaml.Controls#TabView.TabStripHeader` — TabRowControl
- `using:Microsoft.UI.Xaml.Controls#TeachingTip` — TerminalPage, EditColorScheme
- `using:Microsoft.UI.Xaml.Controls#TeachingTip.Content` — TerminalPage
- `using:Microsoft.UI.Xaml.Controls#TreeView` — SnippetsPaneContent, NewTabMenu
- `using:Microsoft.UI.Xaml.Controls#TreeView.ItemTemplate` — NewTabMenu
- `using:Microsoft.UI.Xaml.Controls#TreeViewItem` — SnippetsPaneContent, NewTabMenu
- `using:Microsoft.UI.Xaml.Controls#XamlControlsResources` — App
- `using:TerminalApp#AboutDialog` — TerminalPage
- `using:TerminalApp#CommandPalette` — TerminalPage
- `using:TerminalApp#HighlightedTextControl` — CommandPalette, SnippetsPaneContent, SuggestionsControl
- `using:TerminalApp#MinMaxCloseControl` — TitlebarControl
- `using:TerminalApp#PaletteItemTemplateSelector` — CommandPalette, SuggestionsControl
- `using:TerminalApp#SuggestionsControl` — TerminalPage
- `using:TerminalApp#TabRowControl` — TerminalPage

## Attached properties (11)

- `AutomationProperties.AccessibilityView` — CommandPalette, MinMaxCloseControl, SnippetsPaneContent, TabRowControl, TermControl, AddProfile, Appearances, ColorSchemes, CommonResources, Compatibility, Extensions, GlobalAppearance, Interaction, Launch, NewTabMenu, Profiles_Advanced, Profiles_Appearance, Rendering, SettingContainerStyle, CodeBlock
- `AutomationProperties.HeadingLevel` — AboutDialog
- `AutomationProperties.LocalizedControlType` — SnippetsPaneContent
- `AutomationProperties.Name` — ColorPickupFlyout
- `Control.IsTemplateFocusTarget` — CommonResources
- `Grid.Column` — ColorPickupFlyout, CommandPalette, MarkdownPaneContent, SnippetsPaneContent, SuggestionsControl, TitlebarControl, TermControl, Actions, AddProfile, Appearances, ColorSchemes, CommonResources, EditAction, EditColorScheme, Extensions, IconPicker, Launch, MainPage, NewTabMenu, NullableColorPicker, Profiles_Advanced, Profiles_Appearance, SettingContainerStyle, CodeBlock
- `Grid.ColumnSpan` — TitlebarControl, TermControl, CommonResources, EditAction, Launch, NewTabMenu
- `Grid.Row` — ColorPickupFlyout, CommandPalette, MarkdownPaneContent, SnippetsPaneContent, SuggestionsControl, TerminalPage, TermControl, Appearances, ColorSchemes, CommonResources, EditAction, EditColorScheme, Extensions, Launch, MainPage, NewTabMenu, Profiles_Advanced, Profiles_Appearance, Profiles_Base, Profiles_Terminal
- `Grid.RowSpan` — SnippetsPaneContent, TermControl, Appearances, ColorSchemes, CommonResources, Extensions, Launch, NewTabMenu
- `Storyboard.TargetName` — App, MinMaxCloseControl, SearchBoxControl, TermControl, CommonResources, EditAction
- `Storyboard.TargetProperty` — App, MinMaxCloseControl, SearchBoxControl, TermControl, CommonResources, EditAction

## Markup extensions (5)

- `Binding` — SnippetsPaneContent, Appearances, CommonResources, NewTabMenu, Profiles_Advanced, Profiles_Appearance, SettingContainerStyle
- `StaticResource` — AboutDialog, App, ColorPickupFlyout, CommandPalette, MinMaxCloseControl, SnippetsPaneContent, SuggestionsControl, SearchBoxControl, TermControl, Actions, AddProfile, Appearances, ColorSchemes, CommonResources, Compatibility, EditAction, EditColorScheme, Extensions, GlobalAppearance, IconPicker, Interaction, Launch, MainPage, NewTabMenu, NullableColorPicker, Profiles_Advanced, Profiles_Appearance, Profiles_Base, Profiles_Base_Orphaned, Profiles_Terminal, Rendering, SettingContainerStyle, CodeBlock
- `TemplateBinding` — App, HighlightedTextControlStyle, MinMaxCloseControl, SnippetsPaneContent, TermControl, CommonResources, EditAction, NewTabMenu, SettingContainerStyle, CodeBlock
- `ThemeResource` — App, ColorPickupFlyout, CommandPalette, MarkdownPaneContent, MinMaxCloseControl, SnippetsPaneContent, SuggestionsControl, TabHeaderControl, TabRowControl, TerminalPage, TitlebarControl, SearchBoxControl, TermControl, Actions, Appearances, ColorSchemes, CommonResources, EditAction, EditColorScheme, Launch, MainPage, NewTabMenu, Profiles_Advanced, Profiles_Appearance, SettingContainerStyle, CodeBlock
- `x:Bind` — AboutDialog, CommandPalette, MarkdownPaneContent, SnippetsPaneContent, SuggestionsControl, TabHeaderControl, TabRowControl, TerminalPage, SearchBoxControl, TermControl, Actions, AddProfile, Appearances, ColorSchemes, Compatibility, EditAction, EditColorScheme, Extensions, GlobalAppearance, IconPicker, Interaction, Launch, MainPage, NewTabMenu, NullableColorPicker, Profiles_Advanced, Profiles_Appearance, Profiles_Base, Profiles_Base_Orphaned, Profiles_Terminal, Rendering, CodeBlock
