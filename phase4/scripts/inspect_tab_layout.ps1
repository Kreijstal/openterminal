# Compare the native window hierarchy with the separate UI Automation tree.
# Pass the top-level HWND of an unpackaged Terminal on the current desktop.
param([Parameter(Mandatory)][long]$Window)
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName UIAutomationClient
Add-Type -AssemblyName UIAutomationTypes
if (-not ('TerminalGeometry' -as [type])) {
    Add-Type -TypeDefinition @'
using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;
using System.Text;
public static class TerminalGeometry {
    [StructLayout(LayoutKind.Sequential)]
    private struct Rect { public int Left, Top, Right, Bottom; }
    private delegate bool EnumProc(IntPtr hwnd, IntPtr param);
    [DllImport("user32.dll")] private static extern bool EnumChildWindows(IntPtr hwnd, EnumProc callback, IntPtr param);
    [DllImport("user32.dll")] private static extern bool IsWindowVisible(IntPtr hwnd);
    [DllImport("user32.dll")] public static extern uint GetDpiForWindow(IntPtr hwnd);
    [DllImport("user32.dll")] private static extern bool GetWindowRect(IntPtr hwnd, out Rect rect);
    [DllImport("user32.dll", CharSet=CharSet.Unicode)] private static extern int GetClassName(IntPtr hwnd, StringBuilder name, int count);
    [DllImport("user32.dll")] private static extern uint GetWindowLongW(IntPtr hwnd, int index);
    private static object Measure(IntPtr hwnd) {
        Rect r;
        var name = new StringBuilder(256);
        if (!GetWindowRect(hwnd, out r) || GetClassName(hwnd, name, name.Capacity) == 0)
            throw new InvalidOperationException("Window disappeared during measurement");
        return new { window_class = name.ToString(), visible = IsWindowVisible(hwnd),
            style = GetWindowLongW(hwnd, -16).ToString("X8"),
            ex_style = GetWindowLongW(hwnd, -20).ToString("X8"),
            rect = new int[] { r.Left, r.Top, r.Right-r.Left, r.Bottom-r.Top } };
    }
    public static object[] MeasureTree(IntPtr hwnd) {
        var result = new List<object> { Measure(hwnd) };
        var children = new List<IntPtr>();
        EnumChildWindows(hwnd, delegate(IntPtr child, IntPtr p) { children.Add(child); return true; }, IntPtr.Zero);
        foreach (var child in children) result.Add(Measure(child));
        return result.ToArray();
    }
}
'@
}
$handle = [IntPtr]$Window
$root = [System.Windows.Automation.AutomationElement]::FromHandle($handle)
$condition = New-Object System.Windows.Automation.PropertyCondition(
    [System.Windows.Automation.AutomationElement]::ControlTypeProperty,
    [System.Windows.Automation.ControlType]::TabItem)
$items = $root.FindAll([System.Windows.Automation.TreeScope]::Descendants, $condition)
$tabs = @()
foreach ($item in $items) {
    $bounds = $item.Current.BoundingRectangle
    if ($bounds.IsEmpty) { throw 'Empty tab bounds' }
    $selection = $item.GetCurrentPattern([System.Windows.Automation.SelectionItemPattern]::Pattern)
    $tabs += [ordered]@{
        selected = $selection.Current.IsSelected
        native_window = ($item.Current.NativeWindowHandle -ne 0)
        rect = @($bounds.X, $bounds.Y, $bounds.Width, $bounds.Height)
    }
}
[ordered]@{
    dpi = [TerminalGeometry]::GetDpiForWindow($handle)
    windows = [TerminalGeometry]::MeasureTree($handle)
    tabs = $tabs
} | ConvertTo-Json -Depth 6 -Compress
