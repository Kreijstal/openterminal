# Read the UI Automation tree exposed to a separate client process.
param([Parameter(Mandatory)][long]$Window)
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName UIAutomationClient
Add-Type -AssemblyName UIAutomationTypes
$root = [System.Windows.Automation.AutomationElement]::FromHandle([IntPtr]$Window)
$condition = New-Object System.Windows.Automation.PropertyCondition(
    [System.Windows.Automation.AutomationElement]::ControlTypeProperty,
    [System.Windows.Automation.ControlType]::TabItem)
$tabs = $root.FindAll([System.Windows.Automation.TreeScope]::Descendants, $condition)
$selected = @()
for ($index = 0; $index -lt $tabs.Count; ++$index) {
    $pattern = $tabs.Item($index).GetCurrentPattern([System.Windows.Automation.SelectionItemPattern]::Pattern)
    if ($pattern.Current.IsSelected) {
        $selected += $index
    }
}
# Microsoft exposes TermControl alongside the tab strip. A selected tab
# alone cannot prove which of two identically named shells has focus.
$focused = [System.Windows.Automation.AutomationElement]::FocusedElement
$role = $null
$identity = $null
if ($null -ne $focused -and $focused.Current.ProcessId -eq $root.Current.ProcessId) {
    $node = $focused
    $walker = [System.Windows.Automation.TreeWalker]::ControlViewWalker
    while ($null -ne $node -and $node.Current.ProcessId -eq $root.Current.ProcessId) {
        if ([System.Windows.Automation.Automation]::Compare($node, $root)) {
            $role = $focused.Current.ControlType.ProgrammaticName + ' ' + $focused.Current.ClassName
            $identity = $focused.GetRuntimeId()
            break
        }
        $node = $walker.GetParent($node)
    }
}
@{tab_item_count=$tabs.Count; selected_indices=$selected; role=$role; focus_id=$identity} | ConvertTo-Json -Compress
