#include "tab_automation.h"

#include <uiautomation.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <mutex>
#include <new>

#include "advanced_controls.h"
#include "text.h"

namespace openxaml::winrt {
struct TabAutomation::State {
    std::mutex mutex;
    HWND window = nullptr;
    AccessibleTabs view;
};

namespace {
using State = TabAutomation::State;
using Node = std::uint64_t;
constexpr Node root_id = 0;
enum class Kind { Strip, Tab, Terminal };

RECT ScreenBounds(HWND window, Element* element) {
    auto origin = element->render_origin();
    for (auto* parent = element->visual_parent(); parent; parent = parent->visual_parent()) {
        origin.x += parent->render_origin().x;
        origin.y += parent->render_origin().y;
    }
    const auto size = element->render_size();
    POINT pt{std::lround(origin.x * element->dpi_scale_x), std::lround(origin.y * element->dpi_scale_y)};
    ClientToScreen(window, &pt);
    return {pt.x, pt.y, pt.x + std::lround(size.width * element->dpi_scale_x),
            pt.y + std::lround(size.height * element->dpi_scale_y)};
}

std::wstring Name(Element* element) {
    if (element->visibility() == Visibility::Collapsed) return {};
    if (auto* label = dynamic_cast<TextBlock*>(element)) {
        const auto& text = label->text();
        const int length = MultiByteToWideChar(CP_UTF8, 0, text.data(), text.size(), nullptr, 0);
        std::wstring result(length, L'\0');
        MultiByteToWideChar(CP_UTF8, 0, text.data(), text.size(), result.data(), length);
        return result;
    }
    for (auto* child : element->Children()) {
        auto result = Name(child);
        if (!result.empty()) return result;
    }
    return {};
}

void Inspect(HWND window, Element* element, Element* focused, AccessibleTabs& view) {
    if (!element || element->visibility() == Visibility::Collapsed) return;
    if (auto* tab = dynamic_cast<TabViewItem*>(element)) {
        view.tabs.push_back({tab->render_node_id(), ScreenBounds(window, tab), Name(tab), tab->selected()});
        return;
    }
    const auto surface = element->CaptureExternalSurface();
    if (surface.kind == ExternalSurfaceKind::DxgiSwapChain ||
        surface.kind == ExternalSurfaceKind::CompositionSurfaceHandle) {
        bool focused_here = false;
        for (auto* parent = element; parent; parent = parent->visual_parent())
            if (parent == focused) focused_here = true;
        if (!view.shell_id || focused_here) {
            view.shell_id = element->render_node_id();
            view.shell_bounds = ScreenBounds(window, element);
            view.shell_focused = focused_here;
        }
    }
    for (auto* child : element->Children()) Inspect(window, child, focused, view);
}

class Provider final : public IRawElementProviderSimple, public IRawElementProviderFragment,
                       public IRawElementProviderFragmentRoot, public ISelectionProvider,
                       public ISelectionItemProvider {
public:
    Provider(std::shared_ptr<State> state, Node id, Kind kind)
        : state_(std::move(state)), id_(id), kind_(kind) {}

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** object) override {
        if (!object) return E_POINTER;
        *object = nullptr;
        if (iid == IID_IUnknown || iid == __uuidof(IRawElementProviderSimple))
            *object = static_cast<IRawElementProviderSimple*>(this);
        else if (iid == __uuidof(IRawElementProviderFragment))
            *object = static_cast<IRawElementProviderFragment*>(this);
        else if (kind_ == Kind::Strip && iid == __uuidof(IRawElementProviderFragmentRoot))
            *object = static_cast<IRawElementProviderFragmentRoot*>(this);
        else if (kind_ == Kind::Strip && iid == __uuidof(ISelectionProvider))
            *object = static_cast<ISelectionProvider*>(this);
        else if (kind_ == Kind::Tab && iid == __uuidof(ISelectionItemProvider))
            *object = static_cast<ISelectionItemProvider*>(this);
        if (!*object) return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs_; }
    ULONG STDMETHODCALLTYPE Release() override {
        const ULONG count = --refs_;
        if (!count) delete this;
        return count;
    }
    HRESULT STDMETHODCALLTYPE get_ProviderOptions(ProviderOptions* value) override {
        if (!value) return E_POINTER;
        *value = ProviderOptions_ServerSideProvider;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_HostRawElementProvider(IRawElementProviderSimple** value) override {
        if (!value) return E_POINTER;
        *value = nullptr;
        if (kind_ != Kind::Strip) return S_OK;
        HWND hwnd = Window();
        return hwnd ? UiaHostProviderFromHwnd(hwnd, value) : UIA_E_ELEMENTNOTAVAILABLE;
    }
    HRESULT STDMETHODCALLTYPE GetPatternProvider(PATTERNID pattern, IUnknown** value) override {
        if (!value) return E_POINTER;
        *value = nullptr;
        if (kind_ == Kind::Tab && pattern == UIA_SelectionItemPatternId)
            *value = static_cast<ISelectionItemProvider*>(this);
        if (kind_ == Kind::Strip && pattern == UIA_SelectionPatternId)
            *value = static_cast<ISelectionProvider*>(this);
        if (*value) AddRef();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetPropertyValue(PROPERTYID property, VARIANT* value) override {
        if (!value) return E_POINTER;
        VariantInit(value);
        std::lock_guard guard(state_->mutex);
        if (!Available()) return UIA_E_ELEMENTNOTAVAILABLE;
        switch (property) {
        case UIA_ControlTypePropertyId:
            value->vt = VT_I4;
            value->lVal = kind_ == Kind::Strip ? UIA_TabControlTypeId :
                kind_ == Kind::Tab ? UIA_TabItemControlTypeId : UIA_TextControlTypeId;
            break;
        case UIA_ClassNamePropertyId:
            // Screen readers identify the shell using this exact name.
            // Match TerminalControl/TermControlAutomationPeer.cpp.
            if (kind_ == Kind::Terminal) {
                value->vt = VT_BSTR;
                value->bstrVal = SysAllocString(L"TermControl");
                if (!value->bstrVal) return E_OUTOFMEMORY;
            }
            break;
        case UIA_NamePropertyId: {
            auto* tab = kind_ == Kind::Strip ? nullptr : Find(kind_ == Kind::Tab ? id_ : Selected());
            value->vt = VT_BSTR;
            value->bstrVal = SysAllocString(tab ? tab->name.c_str() : L"Tabs");
            if (!value->bstrVal) return E_OUTOFMEMORY;
            break;
        }
        case UIA_IsEnabledPropertyId:
        case UIA_IsControlElementPropertyId:
        case UIA_IsContentElementPropertyId:
        case UIA_IsKeyboardFocusablePropertyId:
        case UIA_HasKeyboardFocusPropertyId:
            value->vt = VT_BOOL;
            value->boolVal = (property != UIA_HasKeyboardFocusPropertyId ||
                (kind_ == Kind::Terminal && state_->view.shell_focused)) ? VARIANT_TRUE : VARIANT_FALSE;
            break;
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Navigate(NavigateDirection direction, IRawElementProviderFragment** value) override {
        if (!value) return E_POINTER;
        *value = nullptr;
        std::lock_guard guard(state_->mutex);
        if (!Available()) return UIA_E_ELEMENTNOTAVAILABLE;
        const auto& view = state_->view;
        if (kind_ == Kind::Strip) {
            if (!view.tabs.empty() && (direction == NavigateDirection_FirstChild ||
                                       direction == NavigateDirection_LastChild))
                *value = Tab(direction == NavigateDirection_FirstChild ? view.tabs.front().id : view.tabs.back().id);
        } else if (kind_ == Kind::Tab) {
            const auto idx = Find(id_) - view.tabs.data();
            if (direction == NavigateDirection_Parent) *value = Root();
            if (direction == NavigateDirection_NextSibling && idx + 1 < static_cast<int>(view.tabs.size()))
                *value = Tab(view.tabs[idx + 1].id);
            if (direction == NavigateDirection_PreviousSibling && idx > 0) *value = Tab(view.tabs[idx - 1].id);
            if ((direction == NavigateDirection_FirstChild || direction == NavigateDirection_LastChild) &&
                Selected() == id_ && view.shell_id) *value = Shell();
        } else if (direction == NavigateDirection_Parent && Selected()) {
            *value = Tab(Selected());
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetRuntimeId(SAFEARRAY** value) override {
        if (!value) return E_POINTER;
        *value = nullptr;
        if (kind_ == Kind::Strip) return S_OK;
        *value = SafeArrayCreateVector(VT_I4, 0, 3);
        if (!*value) return E_OUTOFMEMORY;
        LONG ids[]{UiaAppendRuntimeId, static_cast<LONG>(id_ >> 32), static_cast<LONG>(id_)};
        for (LONG i = 0; i < 3; ++i) SafeArrayPutElement(*value, &i, &ids[i]);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_BoundingRectangle(UiaRect* value) override {
        if (!value) return E_POINTER;
        std::lock_guard guard(state_->mutex);
        if (!Available()) return UIA_E_ELEMENTNOTAVAILABLE;
        RECT rect{};
        if (kind_ == Kind::Strip) GetWindowRect(state_->window, &rect);
        else rect = kind_ == Kind::Tab ? Find(id_)->bounds : state_->view.shell_bounds;
        *value = {double(rect.left), double(rect.top), double(rect.right - rect.left), double(rect.bottom - rect.top)};
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetEmbeddedFragmentRoots(SAFEARRAY** value) override {
        if (!value) return E_POINTER;
        *value = nullptr;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE SetFocus() override {
        if (kind_ == Kind::Tab) return Select();
        HWND hwnd = Window();
        if (!hwnd) return UIA_E_ELEMENTNOTAVAILABLE;
        ::SetFocus(hwnd);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_FragmentRoot(IRawElementProviderFragmentRoot** value) override {
        if (!value) return E_POINTER;
        *value = Root();
        return *value ? S_OK : E_OUTOFMEMORY;
    }
    HRESULT STDMETHODCALLTYPE ElementProviderFromPoint(double x, double y, IRawElementProviderFragment** value) override {
        if (!value) return E_POINTER;
        std::lock_guard guard(state_->mutex);
        if (!Available()) return UIA_E_ELEMENTNOTAVAILABLE;
        *value = nullptr;
        POINT point{LONG(x), LONG(y)};
        for (const auto& tab : state_->view.tabs)
            if (PtInRect(&tab.bounds, point)) { *value = Tab(tab.id); break; }
        if (!*value && PtInRect(&state_->view.shell_bounds, point)) *value = Shell();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetFocus(IRawElementProviderFragment** value) override {
        if (!value) return E_POINTER;
        std::lock_guard guard(state_->mutex);
        if (!Available()) return UIA_E_ELEMENTNOTAVAILABLE;
        *value = state_->view.shell_focused && Selected() ? Shell() : nullptr;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Select() override {
        HWND hwnd = Window();
        if (!hwnd) return UIA_E_ELEMENTNOTAVAILABLE;
        return SendMessageW(hwnd, kSelectAccessibleTab, id_, 0) ? S_OK : UIA_E_ELEMENTNOTAVAILABLE;
    }
    HRESULT STDMETHODCALLTYPE AddToSelection() override { return Select(); }
    HRESULT STDMETHODCALLTYPE RemoveFromSelection() override { return UIA_E_INVALIDOPERATION; }
    HRESULT STDMETHODCALLTYPE get_IsSelected(BOOL* value) override {
        if (!value) return E_POINTER;
        std::lock_guard guard(state_->mutex);
        if (!Available()) return UIA_E_ELEMENTNOTAVAILABLE;
        *value = Selected() == id_;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_SelectionContainer(IRawElementProviderSimple** value) override {
        if (!value) return E_POINTER;
        *value = Root();
        return *value ? S_OK : E_OUTOFMEMORY;
    }
    HRESULT STDMETHODCALLTYPE GetSelection(SAFEARRAY** value) override {
        if (!value) return E_POINTER;
        std::lock_guard guard(state_->mutex);
        if (!Available()) return UIA_E_ELEMENTNOTAVAILABLE;
        *value = SafeArrayCreateVector(VT_UNKNOWN, 0, Selected() ? 1 : 0);
        if (!*value) return E_OUTOFMEMORY;
        if (auto id = Selected()) {
            LONG index = 0;
            auto* tab = Tab(id);
            if (!tab) return E_OUTOFMEMORY;
            const auto hr = SafeArrayPutElement(*value, &index, static_cast<IRawElementProviderSimple*>(tab));
            tab->Release();
            return hr;
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_CanSelectMultiple(BOOL* value) override {
        if (!value) return E_POINTER;
        *value = FALSE;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_IsSelectionRequired(BOOL* value) override {
        if (!value) return E_POINTER;
        *value = TRUE;
        return S_OK;
    }

private:
    HWND Window() const {
        std::lock_guard guard(state_->mutex);
        return Available() ? state_->window : nullptr;
    }
    const AccessibleTab* Find(Node id) const {
        for (const auto& tab : state_->view.tabs) if (tab.id == id) return &tab;
        return nullptr;
    }
    bool Available() const {
        return state_->window && (kind_ == Kind::Strip ||
            (kind_ == Kind::Tab ? Find(id_) != nullptr : id_ == state_->view.shell_id));
    }
    Node Selected() const {
        for (const auto& tab : state_->view.tabs) if (tab.selected) return tab.id;
        return 0;
    }
    Provider* Root() const { return new (std::nothrow) Provider(state_, root_id, Kind::Strip); }
    Provider* Tab(Node id) const { return new (std::nothrow) Provider(state_, id, Kind::Tab); }
    Provider* Shell() const { return new (std::nothrow) Provider(state_, state_->view.shell_id, Kind::Terminal); }
    std::atomic<ULONG> refs_{1};
    std::shared_ptr<State> state_;
    Node id_;
    Kind kind_;
};
} // namespace

void TabAutomation::Refresh(HWND window, Element* root, Element* focused) {
    if (!state_) state_ = std::make_shared<State>();
    AccessibleTabs current;
    Inspect(window, root, focused, current);
    std::lock_guard guard(state_->mutex);
    state_->window = window;
    state_->view = std::move(current);
}

void TabAutomation::Retire() {
    if (!state_) return;
    std::lock_guard guard(state_->mutex);
    state_->window = nullptr;
}

LRESULT TabAutomation::Provider(HWND window, WPARAM wp, LPARAM lp) {
    if (!state_ || state_->view.tabs.empty()) return 0;
    auto* provider = new (std::nothrow) openxaml::winrt::Provider(state_, root_id, Kind::Strip);
    if (!provider) return 0;
    const auto result = UiaReturnRawElementProvider(window, wp, lp, provider);
    provider->Release();
    return result;
}

bool TabAutomation::Select(Element* root, std::uint64_t id) {
    if (!root || root->visibility() == Visibility::Collapsed) return false;
    if (auto* tab = dynamic_cast<TabViewItem*>(root); tab && tab->render_node_id() == id) {
        tab->RequestSelection();
        return true;
    }
    for (auto* child : root->Children()) if (Select(child, id)) return true;
    return false;
}
} // namespace openxaml::winrt
