#pragma once

#include <windows.h>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace openxaml {
class Element;
}

namespace openxaml::winrt {

// Providers can outlive the XAML tree and be queried on other threads.
// Resolve stable render IDs on the owning UI thread for each request.
struct AccessibleTab {
    std::uint64_t id;
    RECT bounds;
    std::wstring name;
    bool selected;
};
struct AccessibleTabs {
    std::vector<AccessibleTab> tabs;
    std::uint64_t shell_id = 0;
    RECT shell_bounds{};
    bool shell_focused = false;
};
constexpr UINT kSelectAccessibleTab = WM_APP + 0x348;
class TabAutomation {
public:
    void Refresh(HWND window, openxaml::Element* root, openxaml::Element* focused);
    LRESULT Provider(HWND window, WPARAM wp, LPARAM lp);
    void Retire();
    static bool Select(openxaml::Element* root, std::uint64_t id);
    struct State;
private:
    std::shared_ptr<State> state_;
};

} // namespace openxaml::winrt
