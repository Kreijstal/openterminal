#include "native_popups.h"

#include <commctrl.h>
#include <algorithm>
#include <memory>
#include <vector>

namespace openxaml::winrt {
namespace {

bool HighContrast() {
    HIGHCONTRASTW hc{};
    hc.cbSize = sizeof(hc);
    return SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0) &&
           (hc.dwFlags & HCF_HIGHCONTRASTON);
}

HFONT Font(int height, int weight = FW_NORMAL) {
    return CreateFontW(-height, 0, 0, 0, weight, FALSE, FALSE, FALSE,
                       DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                       CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
}

struct Dialog {
    HWND owner, focus;
    DialogOptions options;
    std::function<void(int, bool)> complete;
    HFONT font{}, title_font{};
    HBRUSH background{};
    HWND check{};
    int result = 0;
    bool checked = false;
    bool shown = false;

    ~Dialog() {
        DeleteObject(font);
        DeleteObject(title_font);
        DeleteObject(background);
    }
};

constexpr int first_button = 100;
constexpr int check_button = 110;

LRESULT CALLBACK ButtonProc(HWND button, UINT msg, WPARAM wp, LPARAM lp,
                            UINT_PTR, DWORD_PTR) {
    if (msg == WM_KEYDOWN) {
        HWND dialog = GetParent(button);
        if (wp == VK_ESCAPE) return SendMessageW(dialog, WM_CLOSE, 0, 0);
        if (wp == VK_RETURN) return SendMessageW(button, BM_CLICK, 0, 0);
        if (wp == VK_TAB || wp == VK_LEFT || wp == VK_RIGHT) {
            SetFocus(GetNextDlgTabItem(dialog, button,
                wp == VK_LEFT || (wp == VK_TAB && GetKeyState(VK_SHIFT) < 0)));
            return 0;
        }
    }
    return DefSubclassProc(button, msg, wp, lp);
}

LRESULT CALLBACK DialogProc(HWND window, UINT msg, WPARAM wp, LPARAM lp) {
    auto* state = reinterpret_cast<Dialog*>(GetWindowLongPtrW(window, GWLP_USERDATA));
    if (msg == WM_NCCREATE) {
        state = static_cast<Dialog*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);
        SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(state));
    }
    if (!state) return DefWindowProcW(window, msg, wp, lp);
    switch (msg) {
    case WM_DRAWITEM: {
        auto& d = *reinterpret_cast<DRAWITEMSTRUCT*>(lp);
        if (d.CtlType != ODT_BUTTON || d.CtlID < first_button ||
            d.CtlID >= first_button + 3) break;
        const int id = d.CtlID - first_button;
        const int saved = SaveDC(d.hDC);
        SelectObject(d.hDC, state->font);
        SetBkMode(d.hDC, TRANSPARENT);
        SetTextColor(d.hDC, (d.itemState & ODS_DISABLED) ? RGB(142,142,142) : RGB(250,250,250));
        SetDCBrushColor(d.hDC, (d.itemState & ODS_SELECTED) ? RGB(55,55,55) :
                        id == 1 ? RGB(0,98,165) : RGB(68,68,68));
        FillRect(d.hDC, &d.rcItem, static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
        DrawTextW(d.hDC, state->options.buttons[id].c_str(), -1, &d.rcItem,
                  DT_CENTER | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
        if (d.itemState & ODS_FOCUS) {
            InflateRect(&d.rcItem, -2, -2);
            DrawFocusRect(d.hDC, &d.rcItem);
        }
        RestoreDC(d.hDC, saved);
        return TRUE;
    }
    case WM_CTLCOLORBTN:
    case WM_CTLCOLORSTATIC: {
        HDC dc = reinterpret_cast<HDC>(wp);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, state->options.dark ? RGB(245,245,245) : GetSysColor(COLOR_WINDOWTEXT));
        return reinterpret_cast<LRESULT>(state->background);
    }
    case WM_ERASEBKGND: {
        RECT bounds{};
        GetClientRect(window, &bounds);
        FillRect(reinterpret_cast<HDC>(wp), &bounds, state->background);
        return 1;
    }
    case WM_KEYDOWN:
        if (wp != VK_ESCAPE) break;
        [[fallthrough]];
    case WM_CLOSE:
        DestroyWindow(window);
        return 0;
    case WM_COMMAND:
        if (HIWORD(wp) == BN_CLICKED && LOWORD(wp) >= first_button &&
            LOWORD(wp) < first_button + 3 && IsWindowEnabled(reinterpret_cast<HWND>(lp))) {
            state->result = LOWORD(wp) - first_button;
            state->checked = state->check &&
                SendMessageW(state->check, BM_GETCHECK, 0, 0) == BST_CHECKED;
            DestroyWindow(window);
            return 0;
        }
        break;
    case WM_DESTROY:
        if (state->shown && IsWindow(state->owner)) {
            EnableWindow(state->owner, TRUE);
            SetActiveWindow(state->owner);
            if (IsWindow(state->focus)) SetFocus(state->focus);
        }
        break;
    case WM_NCDESTROY:
        SetWindowLongPtrW(window, GWLP_USERDATA, 0);
        if (state->shown) {
            std::unique_ptr<Dialog> owned(state);
            state->complete(state->result, state->checked);
        }
        break;
    }
    return DefWindowProcW(window, msg, wp, lp);
}

}  // namespace

HWND ShowDialogWindow(HWND owner, DialogOptions options,
                      std::function<void(int, bool)> complete) {
    WNDCLASSW cls{};
    cls.hInstance = GetModuleHandleW(nullptr);
    cls.lpszClassName = L"OpenXaml.ContentDialog";
    cls.lpfnWndProc = DialogProc;
    cls.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
    if (!RegisterClassW(&cls) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
        return nullptr;
    auto state = std::make_unique<Dialog>();
    state->owner = owner;
    state->focus = GetFocus();
    state->options = std::move(options);
    state->complete = std::move(complete);
    auto& spec = state->options;
    if (HighContrast()) spec.dark = false;
    state->background = CreateSolidBrush(spec.dark ? RGB(38,38,38) : GetSysColor(COLOR_WINDOW));
    const auto px = [dpi = GetDpiForWindow(owner)](int x) { return MulDiv(x, dpi, 96); };
    state->font = Font(px(16));
    state->title_font = Font(px(21), FW_SEMIBOLD);
    RECT bounds{};
    GetWindowRect(owner, &bounds);
    const int width = px(460);
    int body_height = 0;
    if (!spec.body.empty()) {
        HDC dc = GetDC(owner);
        auto previous = SelectObject(dc, state->font);
        RECT body{0, 0, px(410), 0};
        DrawTextW(dc, spec.body.c_str(), -1, &body, DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX);
        SelectObject(dc, previous);
        ReleaseDC(owner, dc);
        body_height = std::min<int>(body.bottom + px(8), px(300));
    }
    const int height = px(154 + (spec.check.empty() ? 0 : 36)) + body_height;
    HWND window = CreateWindowExW(WS_EX_DLGMODALFRAME, cls.lpszClassName,
        spec.title.c_str(), WS_POPUP | WS_CLIPCHILDREN,
        (bounds.left + bounds.right - width) / 2, (bounds.top + bounds.bottom - height) / 2,
        width, height, owner, nullptr, cls.hInstance, state.get());
    if (!window) return nullptr;
    auto add = [&](const wchar_t* type, const std::wstring& label, DWORD style,
                   int id, int x, int y, int w, int h, HFONT font) {
        HWND child = CreateWindowExW(0, type, label.c_str(), WS_CHILD | WS_VISIBLE | style,
            x, y, w, h, window, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
            cls.hInstance, nullptr);
        SendMessageW(child, WM_SETFONT, reinterpret_cast<WPARAM>(font), FALSE);
        if (id) SetWindowSubclass(child, ButtonProc, 1, 0);
        return child;
    };
    add(L"STATIC", spec.title, SS_NOPREFIX, 0, px(24), px(18), px(410), px(62), state->title_font);
    int y = px(78);
    if (!spec.body.empty()) {
        add(L"STATIC", spec.body, SS_NOPREFIX, 0, px(24), y, px(410), body_height, state->font);
        y += body_height;
    }
    if (!spec.check.empty())
        state->check = add(L"BUTTON", spec.check, WS_TABSTOP | BS_AUTOCHECKBOX,
                           check_button, px(24), y, px(410), px(28), state->font);
    int count = 0;
    for (const auto& text : spec.buttons) count += !text.empty();
    int x = px(24);
    HWND initial = nullptr;
    for (int i : {1, 2, 0}) {
        if (spec.buttons[i].empty()) continue;
        const int w = px(414) / count - px(6);
        HWND button = add(L"BUTTON", spec.buttons[i], WS_TABSTOP | (spec.dark ? BS_OWNERDRAW : BS_PUSHBUTTON),
                          first_button + i, x, height - px(60), w, px(36), state->font);
        EnableWindow(button, spec.enabled[i]);
        if (spec.enabled[i] && (!initial || i == spec.default_button)) initial = button;
        x += w + px(6);
    }
    state->shown = true;
    state.release();  // WM_NCDESTROY owns the state from this point.
    EnableWindow(owner, FALSE);
    ShowWindow(window, SW_SHOW);
    if (initial) SetFocus(initial);
    return window;
}

namespace {

struct MenuRow {
    std::wstring name, shortcut;
    bool separator;
};

struct MenuStyle {
    std::vector<std::unique_ptr<MenuRow>> rows;
    HFONT font;
    HBRUSH background;
    HBRUSH highlight;
    int dpi;

    explicit MenuStyle(HWND owner) : dpi(GetDpiForWindow(owner)) {
        font = Font(Pixels(15));
        background = CreateSolidBrush(RGB(40,40,40));
        highlight = CreateSolidBrush(RGB(64,64,64));
    }
    ~MenuStyle() {
        DeleteObject(font);
        DeleteObject(background);
        DeleteObject(highlight);
    }

    int Pixels(int value) const { return MulDiv(value, dpi, 96); }

    void Apply(HMENU menu) {
        MENUINFO info{};
        info.cbSize = sizeof(info);
        info.fMask = MIM_BACKGROUND;
        info.hbrBack = background;
        SetMenuInfo(menu, &info);
        for (int i = 0; i < GetMenuItemCount(menu); ++i) {
            MENUITEMINFOW item{};
            item.cbSize = sizeof(item);
            item.fMask = MIIM_FTYPE | MIIM_STRING | MIIM_SUBMENU;
            if (!GetMenuItemInfoW(menu, i, TRUE, &item)) continue;
            std::wstring text(++item.cch, L'\0');
            item.dwTypeData = text.data();
            if (!GetMenuItemInfoW(menu, i, TRUE, &item)) continue;
            text.resize(item.cch);
            if (item.hSubMenu) Apply(item.hSubMenu);
            auto& row = rows.emplace_back(std::make_unique<MenuRow>());
            const auto tab = text.find(L'\t');
            row->name = text.substr(0, tab);
            if (tab != std::wstring::npos) row->shortcut = text.substr(tab + 1);
            row->separator = (item.fType & MFT_SEPARATOR) != 0;
            item.fMask = MIIM_FTYPE | MIIM_DATA;
            item.fType |= MFT_OWNERDRAW;
            item.dwItemData = reinterpret_cast<ULONG_PTR>(row.get());
            SetMenuItemInfoW(menu, i, TRUE, &item);
        }
    }

    const MenuRow* Find(ULONG_PTR data) const {
        for (const auto& row : rows)
            if (data == reinterpret_cast<ULONG_PTR>(row.get())) return row.get();
        return nullptr;
    }
};

LRESULT CALLBACK MenuProc(HWND owner, UINT msg, WPARAM wp, LPARAM lp,
                          UINT_PTR, DWORD_PTR data) {
    auto& style = *reinterpret_cast<MenuStyle*>(data);
    if (msg == WM_MEASUREITEM && wp == 0) {
        auto& m = *reinterpret_cast<MEASUREITEMSTRUCT*>(lp);
        if (const auto* row = style.Find(m.itemData)) {
            HDC dc = GetDC(owner);
            auto old = SelectObject(dc, style.font);
            SIZE label{}, shortcut{};
            GetTextExtentPoint32W(dc, row->name.data(), row->name.size(), &label);
            GetTextExtentPoint32W(dc, row->shortcut.data(), row->shortcut.size(), &shortcut);
            SelectObject(dc, old);
            ReleaseDC(owner, dc);
            m.itemWidth = label.cx + shortcut.cx + style.Pixels(62);
            m.itemHeight = style.Pixels(row->separator ? 9 : 34);
            return TRUE;
        }
    } else if (msg == WM_DRAWITEM && wp == 0) {
        const auto& d = *reinterpret_cast<DRAWITEMSTRUCT*>(lp);
        if (const auto* row = style.Find(d.itemData)) {
            HDC dc = d.hDC;
            RECT bounds = d.rcItem;
            int saved = SaveDC(dc);
            FillRect(dc, &bounds, d.itemState & ODS_SELECTED ? style.highlight : style.background);
            InflateRect(&bounds, -style.Pixels(16), 0);
            if (row->separator) {
                bounds.top = (bounds.top + bounds.bottom) / 2;
                bounds.bottom = bounds.top + 1;
                FillRect(dc, &bounds, style.highlight);
            } else {
                SelectObject(dc, style.font);
                SetBkMode(dc, TRANSPARENT);
                SetTextColor(dc, d.itemState & ODS_DISABLED ? RGB(143,143,143) : RGB(245,245,245));
                constexpr UINT flags = DT_NOPREFIX | DT_SINGLELINE | DT_VCENTER;
                DrawTextW(dc, row->name.c_str(), -1, &bounds, flags);
                SetTextColor(dc, RGB(174,174,174));
                DrawTextW(dc, row->shortcut.c_str(), -1, &bounds, flags | DT_RIGHT);
            }
            RestoreDC(dc, saved);
            return TRUE;
        }
    }
    return DefSubclassProc(owner, msg, wp, lp);
}

}  // namespace

HWND ShowToolTipWindow(HWND owner, const std::wstring& text) {
    if (!owner || text.empty()) return nullptr;
    POINT cursor{};
    if (!GetCursorPos(&cursor)) return nullptr;
    HWND tooltip = CreateWindowExW(WS_EX_TOPMOST | WS_EX_NOACTIVATE, TOOLTIPS_CLASSW,
        nullptr, WS_POPUP | TTS_NOPREFIX | TTS_ALWAYSTIP, CW_USEDEFAULT, CW_USEDEFAULT,
        CW_USEDEFAULT, CW_USEDEFAULT, owner, nullptr, GetModuleHandleW(nullptr), nullptr);
    if (!tooltip) return nullptr;
    TOOLINFOW info{};
    info.cbSize = sizeof(info);
    info.hwnd = owner;
    info.uFlags = TTF_TRACK | TTF_ABSOLUTE;
    info.lpszText = const_cast<wchar_t*>(text.c_str());
    if (!SendMessageW(tooltip, TTM_ADDTOOLW, 0, reinterpret_cast<LPARAM>(&info))) {
        DestroyWindow(tooltip);
        return nullptr;
    }
    SendMessageW(tooltip, TTM_SETMAXTIPWIDTH, 0, 480);
    SendMessageW(tooltip, TTM_TRACKPOSITION, 0, MAKELPARAM(cursor.x, cursor.y + 22));
    SendMessageW(tooltip, TTM_TRACKACTIVATE, TRUE, reinterpret_cast<LPARAM>(&info));
    return tooltip;
}

UINT TrackFlyoutMenu(HWND owner, HMENU menu, POINT position, bool dark) {
    // Keep native navigation, submenus and dismissal. Only substitute the
    // drawing in dark mode, and only for this menu's lifetime.
    MenuStyle style(owner);
    auto id = reinterpret_cast<UINT_PTR>(&style);
    const bool custom = dark && !HighContrast() && SetWindowSubclass(owner, MenuProc, id, id);
    if (custom) style.Apply(menu);
    UINT selected = TrackPopupMenuEx(menu,
        TPM_RETURNCMD | TPM_LEFTALIGN | TPM_TOPALIGN | TPM_RIGHTBUTTON,
        position.x, position.y + 2, owner, nullptr);
    if (custom) RemoveWindowSubclass(owner, MenuProc, id);
    DestroyMenu(menu);
    return selected;
}

}  // namespace openxaml::winrt
