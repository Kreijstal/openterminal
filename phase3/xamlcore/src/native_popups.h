#pragma once

#include <windows.h>
#include <functional>
#include <string>

namespace openxaml::winrt {

struct DialogOptions {
    std::wstring title, body, check;
    std::wstring buttons[3]; // close, primary, secondary
    bool enabled[3]{true, true, true};
    int default_button = 0;
    bool dark = true;
};

// The caller retains the operation until the window delivers its single
// completion callback. The result uses ContentDialogResult's numeric values.
HWND ShowDialogWindow(HWND owner, DialogOptions options,
                      std::function<void(int, bool)> complete);
HWND ShowToolTipWindow(HWND owner, const std::wstring& text);
UINT TrackFlyoutMenu(HWND owner, HMENU menu, POINT position, bool dark);

}  // namespace openxaml::winrt
