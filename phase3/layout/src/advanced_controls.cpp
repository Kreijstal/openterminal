#include "advanced_controls.h"

#include <algorithm>
#include <cmath>
#include <limits>

#include "chrome.h"
#include "markup.h"
#include "text.h"

namespace openxaml {
namespace {

const std::vector<std::string> kUserControlOwners = {
    "UserControl", "ContentControl", "Control", kTextPropertyOwner,
    "FrameworkElement", "UIElement"};
const std::vector<std::string> kPageOwners = {
    "Page", "UserControl", "ContentControl", "Control", kTextPropertyOwner,
    "FrameworkElement", "UIElement"};
const std::vector<std::string> kFrameOwners = {
    "Frame", "ContentControl", "Control", kTextPropertyOwner, "FrameworkElement", "UIElement"};
const std::vector<std::string> kItemsOwners = {
    "ItemsControl", "Control", kTextPropertyOwner, "FrameworkElement", "UIElement"};
const std::vector<std::string> kListOwners = {
    "ListView", "ListViewBase", "Selector", "ItemsControl", "Control", kTextPropertyOwner,
    "FrameworkElement", "UIElement"};
const std::vector<std::string> kPopupOwners = {
    "Popup", "ContentControl", "Control", kTextPropertyOwner, "FrameworkElement", "UIElement"};

}  // namespace

const std::vector<std::string>& UserControl::Owners() { return kUserControlOwners; }
const std::vector<std::string>& Page::Owners() { return kPageOwners; }
const std::vector<std::string>& Frame::Owners() { return kFrameOwners; }
const std::vector<std::string>& ItemsControl::Owners() { return kItemsOwners; }
const std::vector<std::string>& ListView::Owners() { return kListOwners; }
const std::vector<std::string>& Popup::Owners() { return kPopupOwners; }

Size UserControl::MeasureOverride(Size available) {
    const std::vector<Element*> children = Children();
    if (children.empty()) return {};
    Element* const content = children.front();
    content->Measure(available);
    return content->desired_size();
}

Size UserControl::ArrangeOverride(Size final_size) {
    const std::vector<Element*> children = Children();
    if (!children.empty()) {
        children.front()->Arrange({0.0, 0.0, final_size.width, final_size.height});
    }
    return final_size;
}

Size Page::MeasureOverride(Size available) {
    const std::vector<Element*> children = Children();
    if (children.empty()) return {};
    Element* const content = children.front();
    content->Measure(available);
    return content->desired_size();
}

Size Page::ArrangeOverride(Size final_size) {
    const std::vector<Element*> children = Children();
    if (!children.empty()) {
        children.front()->Arrange({0.0, 0.0, final_size.width, final_size.height});
    }
    return final_size;
}

void Frame::RegisterPage(std::string type, PageFactory factory) {
    if (type.empty() || !factory) throw MarkupError("a Frame page registration needs a type and factory");
    factories_[std::move(type)] = std::move(factory);
}

bool Frame::Realize(size_t position) {
    if (position >= journal_.size()) return false;
    const NavigationEntry& entry = journal_[position];
    const auto found = factories_.find(entry.page_type);
    if (found == factories_.end()) return false;
    std::unique_ptr<Page> page = found->second(entry.parameter);
    if (!page) throw MarkupError("the page factory for '" + entry.page_type + "' returned null");
    SetContent(std::move(page));
    position_ = position;
    return true;
}

bool Frame::Navigate(const std::string& type, PropertyValue parameter) {
    if (!factories_.count(type)) return false;
    if (!journal_.empty() && position_ + 1 < journal_.size())
        journal_.erase(journal_.begin() + static_cast<std::ptrdiff_t>(position_ + 1), journal_.end());
    journal_.push_back({type, std::move(parameter)});
    return Realize(journal_.size() - 1);
}

bool Frame::GoBack() { return CanGoBack() && Realize(position_ - 1); }
bool Frame::GoForward() { return CanGoForward() && Realize(position_ + 1); }

const NavigationEntry* Frame::CurrentEntry() const {
    return journal_.empty() ? nullptr : &journal_[position_];
}

void ItemsControl::SetItems(size_t count, ItemFactory factory) {
    if (count && !factory) throw MarkupError("an ItemsControl with items needs an item factory");
    for (auto& [index, container] : realized_) OnContainerRecycled(index, *container);
    realized_.clear();
    item_count_ = count;
    item_factory_ = std::move(factory);
    UpdateRealization();
}

void ItemsControl::SetViewport(double offset, double extent) {
    if (offset < 0.0 || extent < 0.0)
        throw MarkupError("an ItemsControl viewport cannot be negative");
    viewport_offset_ = offset;
    viewport_extent_ = extent;
    UpdateRealization();
}

void ItemsControl::set_item_extent(double value) {
    if (!(value > 0.0) || !std::isfinite(value))
        throw MarkupError("an ItemsControl item extent must be finite and positive");
    item_extent_ = value;
    UpdateRealization();
}

void ItemsControl::UpdateRealization() {
    size_t first = 0;
    size_t last = 0;
    if (item_count_) {
        first = std::min(item_count_ - 1, static_cast<size_t>(viewport_offset_ / item_extent_));
        const double visible = viewport_extent_ > 0.0 ? viewport_extent_ : item_extent_;
        last = std::min(item_count_, static_cast<size_t>(std::ceil(
                                          (viewport_offset_ + visible) / item_extent_)));
        first = first > cache_length_ ? first - cache_length_ : 0;
        last = std::min(item_count_, last + cache_length_);
    }

    for (auto it = realized_.begin(); it != realized_.end();) {
        if (it->first < first || it->first >= last) {
            OnContainerRecycled(it->first, *it->second);
            it = realized_.erase(it);
        } else {
            ++it;
        }
    }
    for (size_t index = first; index < last; ++index) {
        if (realized_.count(index)) continue;
        std::unique_ptr<Element> container = item_factory_(index);
        if (!container) throw MarkupError("the item factory returned null");
        Adopt(*container);
        OnContainerRealized(index, *container);
        realized_.emplace(index, std::move(container));
    }
}

std::pair<size_t, size_t> ItemsControl::RealizedRange() const {
    if (realized_.empty()) return {0, 0};
    return {realized_.begin()->first, realized_.rbegin()->first + 1};
}

Element* ItemsControl::ContainerFromIndex(size_t index) const {
    const auto found = realized_.find(index);
    return found == realized_.end() ? nullptr : found->second.get();
}

size_t ItemsControl::IndexFromContainer(const Element* container) const {
    for (const auto& [index, item] : realized_)
        if (item.get() == container) return index;
    return std::numeric_limits<size_t>::max();
}

std::vector<Element*> ItemsControl::Children() const {
    std::vector<Element*> result;
    result.reserve(realized_.size());
    for (const auto& [index, child] : realized_) {
        (void)index;
        result.push_back(child.get());
    }
    return result;
}

Size ItemsControl::MeasureOverride(Size available) {
    if (viewport_extent_ <= 0.0 && std::isfinite(available.height))
        viewport_extent_ = available.height;
    UpdateRealization();
    double width = 0.0;
    for (auto& [index, child] : realized_) {
        (void)index;
        child->Measure({available.width, item_extent_});
        width = std::max(width, child->desired_size().width);
    }
    const double total = item_count_ * item_extent_;
    const double height = std::isfinite(available.height) ? std::min(total, available.height) : total;
    return {width, height};
}

Size ItemsControl::ArrangeOverride(Size final_size) {
    for (auto& [index, child] : realized_) {
        const double y = index * item_extent_ - viewport_offset_;
        child->Arrange({0.0, y, final_size.width, item_extent_});
    }
    return final_size;
}

void ItemsControl::OnContainerRealized(size_t index, Element& container) {
    (void)index;
    (void)container;
}
void ItemsControl::OnContainerRecycled(size_t index, Element& container) {
    (void)index;
    (void)container;
}

void ListView::set_selection_mode(SelectionMode mode) {
    if (selection_mode_ == mode) return;
    selection_mode_ = mode;
    if (mode == SelectionMode::None) selected_.clear();
    if (mode == SelectionMode::Single && selected_.size() > 1) {
        const size_t keep = *selected_.begin();
        selected_.clear();
        selected_.insert(keep);
    }
    NotifySelection();
}

bool ListView::Select(size_t index, bool extend) {
    if (index >= item_count() || selection_mode_ == SelectionMode::None) return false;
    const std::set<size_t> before = selected_;
    if (selection_mode_ == SelectionMode::Single || !extend) selected_.clear();
    selected_.insert(index);
    if (selected_ != before) NotifySelection();
    return true;
}

void ListView::ClearSelection() {
    if (selected_.empty()) return;
    selected_.clear();
    NotifySelection();
}

std::vector<size_t> ListView::selected_indices() const {
    return {selected_.begin(), selected_.end()};
}

void ListView::NotifySelection() {
    if (selection_changed_) selection_changed_(selected_indices());
}

namespace {

// WinUI 2.8.4 TabView.xaml and TabView_themeresources.xaml. The list
// presenter reserves four DIPs on either side for the selected tab arcs.
constexpr double kTabRowHeight = 32.0;
constexpr double kMinimumTabWidth = 100.0;
constexpr double kMaximumTabWidth = 240.0;
constexpr double kLeftColumnMinimum = 2.0;
constexpr double kListInset = 2.0 + 4.0;
constexpr double kTabIconWidth = 16.0;
constexpr double kTabCloseWidth = 32.0;
constexpr double kTabCloseHeight = 24.0;

struct TabStrip {
    double header = 0.0;
    double footer = 0.0;
    size_t count = 0;

    double start() const { return std::max(header, kLeftColumnMinimum) + kListInset; }
    double end() const { return kListInset + footer; }
    double equal_width(double available) const {
        if (!count) return 0.0;
        return std::clamp((available - start() - end()) / count,
                          kMinimumTabWidth, kMaximumTabWidth);
    }
};

// The WinRT collection projects the header, tabs and footer in visual order.
TabStrip MeasureStrip(const std::vector<Element*>& children, double width, bool measure) {
    TabStrip strip;
    for (auto* child : children) {
        if (dynamic_cast<TabViewItem*>(child)) {
            if (child->visibility() == Visibility::Visible) ++strip.count;
        } else {
            if (measure) child->Measure({width, kTabRowHeight});
            (strip.count ? strip.footer : strip.header) += child->desired_size().width;
        }
    }
    return strip;
}

// A plain title can be projected through a presenter and a UserControl.
// A header with a badge, editor or other visible content owns its layout.
const TextBlock* SingleTitle(const Element* node) {
    while (node) {
        if (const auto* title = dynamic_cast<const TextBlock*>(node)) return title;
        const auto children = node->Children();
        node = nullptr;
        for (auto* child : children) {
            if (child->visibility() == Visibility::Collapsed) continue;
            if (node) return nullptr;
            node = child;
        }
    }
    return nullptr;
}

struct TabChrome {
    bool icon;
    bool close;
    bool compact;
    explicit TabChrome(const std::vector<Element*>& children, bool collapsed)
        : icon(children.size() > 2 && children[2]->visibility() == Visibility::Visible),
          close(children.size() > 1 && children[1]->visibility() == Visibility::Visible),
          compact(collapsed) {}

    // One DIP of border on each side, icon margin 10, close margin 4.
    // Compact retains the icon column even if the icon hasn't loaded.
    double left() const {
        return 1.0 + 8.0 + (compact ? kTabIconWidth : icon ? kTabIconWidth + 10.0 : 0.0);
    }
    double right() const {
        return (close ? 4.0 + kTabCloseWidth + 4.0 : 8.0) + 1.0;
    }
    double width() const { return left() + right(); }
};

}  // namespace

void TabView::set_width_mode(TabViewWidthMode value) {
    if (width_mode_ == value) return;
    width_mode_ = value;
    InvalidateRender(true);
}

Size TabView::MeasureOverride(Size available) {
    const auto children = Children();
    const auto strip = MeasureStrip(children, available.width, true);
    const double equal = strip.equal_width(available.width);
    double width = strip.start() + strip.end();
    double height = kTabRowHeight;
    for (auto* child : children) {
        if (auto* tab = dynamic_cast<TabViewItem*>(child)) {
            const bool fixed = width_mode_ == TabViewWidthMode::Equal;
            tab->Measure({fixed ? equal : available.width, kTabRowHeight});
            if (tab->visibility() == Visibility::Visible)
                width += fixed ? equal : tab->desired_size().width;
        }
        height = std::max(height, child->desired_size().height);
    }
    return {std::min(width, available.width), height};
}

Size TabView::ArrangeOverride(Size final_size) {
    const auto children = Children();
    const auto strip = MeasureStrip(children, final_size.width, false);
    const double equal = strip.equal_width(final_size.width);
    double x = 0.0;
    bool in_tabs = false;
    for (auto* child : children) {
        if (auto* tab = dynamic_cast<TabViewItem*>(child)) {
            if (tab->visibility() == Visibility::Collapsed) {
                tab->Arrange({});
                continue;
            }
            if (!in_tabs) x = strip.start();
            in_tabs = true;
            const double width = width_mode_ == TabViewWidthMode::Equal
                                     ? equal : tab->desired_size().width;
            const double wing = tab->overhang();
            tab->Arrange({x - wing, 0.0, width + 2.0 * wing, final_size.height});
            x += width;
        } else {
            if (in_tabs) {
                x += kListInset;
                in_tabs = false;
            }
            const double width = child->desired_size().width;
            child->Arrange({x, 0.0, width, final_size.height});
            x += width;
        }
    }
    return final_size;
}

bool TabViewItem::compact() const {
    auto* row = dynamic_cast<const TabView*>(visual_parent());
    return !selected_ && row && row->width_mode() == TabViewWidthMode::Compact;
}

void TabViewItem::set_selected(bool value) {
    if (selected_ == value) return;
    selected_ = value;
    if (value) SetValue(TextWeightProperty(), static_cast<int>(TextWeight::SemiBold));
    else ClearValue(TextWeightProperty());
    InvalidateRender(true);
}

BrushValue TabViewItem::header_background() const {
    // Terminal clears Background to transparent after selection changes.
    // The selected background is a separate path in the WinUI template.
    if (!selected_) return background_brush();
    return BrushValue::Themed({255, 12, 12, 12}, {255, 255, 255, 255});
}

Size TabViewItem::MeasureOverride(Size available) {
    const auto children = Children();
    const TabChrome chrome(children, compact());
    const double header_width = chrome.compact ? 0.0 :
        std::max(0.0, available.width - chrome.width());
    const auto measured = ContentControl::MeasureOverride({header_width, available.height});
    if (chrome.close) children[1]->Measure({kTabCloseWidth, kTabCloseHeight});
    if (chrome.icon) children[2]->Measure({kTabIconWidth, kTabIconWidth});
    double title = chrome.compact ? 0.0 : measured.width;
    header_clipped_ = false;
    const auto* row = dynamic_cast<const TabView*>(visual_parent());
    if (row && row->width_mode() != TabViewWidthMode::Equal &&
        !children.empty() && title > 0.0 && use_layout_rounding()) {
        // Windows rounds a content-sized tab to the nearest pixel. When
        // TextBlock's enclosing pixel is wider, the tab clips its arcs to
        // the layout slot. Keep the text's own desired size unchanged.
        if (const auto* text = SingleTitle(children.front())) {
            const double ink = text->measured_text_width();
            const double rounded = RoundLayoutValue(ink, dpi_scale_x);
            if (rounded < ink && !AreClose(rounded, ink) &&
                AreClose(title, text->desired_size().width) &&
                AreClose(title, rounded + 1.0 / dpi_scale_x)) {
                title = rounded;
                header_clipped_ = true;
            }
        }
    }
    return {std::min(available.width, chrome.width() + title), kTabRowHeight};
}

Size TabViewItem::ArrangeOverride(Size final_size) {
    const auto children = Children();
    if (children.empty()) return final_size;
    const TabChrome chrome(children, compact());
    const double width = std::max(0.0, final_size.width - 2 * overhang());
    const double header_width = chrome.compact ? 0.0 : std::max(0.0, width - chrome.width());
    auto* header = children.front();
    header->Arrange({overhang() + chrome.left(), 0.0, header_width, final_size.height});
    if (chrome.close) {
        children[1]->Arrange({overhang() + std::max(0.0, width - kTabCloseWidth - 5.0),
                              (final_size.height - kTabCloseHeight) / 2.0,
                              kTabCloseWidth, kTabCloseHeight});
    }
    if (chrome.icon) {
        children[2]->Arrange({overhang() + 9.0, (final_size.height - kTabIconWidth) / 2.0,
                              kTabIconWidth, kTabIconWidth});
    }
    return final_size;
}

Size Popup::MeasureOverride(Size available) {
    return is_open_ ? ContentControl::MeasureOverride(available) : Size{};
}

Size Popup::ArrangeOverride(Size final_size) {
    return is_open_ ? ContentControl::ArrangeOverride(final_size) : Size{};
}

void Flyout::ShowAt(Element& placement_target) {
    if (popup_.is_open()) return;
    if (opening_) opening_();
    placement_target_ = &placement_target;
    popup_.set_is_open(true);
    if (opened_) opened_();
}

void Flyout::Hide() {
    if (!popup_.is_open()) return;
    if (closing_) closing_();
    popup_.set_is_open(false);
    placement_target_ = nullptr;
    if (closed_) closed_();
}

MuxContentControl::MuxContentControl(std::string name) : type_name_(std::move(name)) {
    const size_t dot = type_name_.find_last_of('.');
    owners_ = {dot == std::string::npos ? type_name_ : type_name_.substr(dot + 1),
               "ContentControl", "Control", kTextPropertyOwner, "FrameworkElement", "UIElement"};
}

Size NavigationViewItem::MeasureOverride(Size available) {
    for (auto* child : Children()) {
        if (child == icon) child->Measure({16, 16});
        else if (child == badge) child->Measure({34, 16});
        else child->Measure({std::max(0., available.width - (badge ? 96 : 56)), 36});
    }
    return {std::isfinite(available.width) ? available.width : 0., 36};
}

Size NavigationViewItem::ArrangeOverride(Size size) {
    for (auto* child : Children()) {
        if (child == icon) child->Arrange({12, (size.height - 16) / 2, 16, 16});
        else if (child == badge) child->Arrange({size.width - 47, (size.height - 16) / 2, 33, 16});
        else child->Arrange({44, (size.height - child->desired_size().height) / 2,
                             std::max(0., size.width - (badge ? 96 : 56)), child->desired_size().height});
    }
    return size;
}

namespace {
constexpr double navigation_row = 40;
constexpr double navigation_header = 44;
constexpr double navigation_footer = 56;
}

double NavigationView::PaneWidth(double width) const {
    if (!pane_visible) return 0;
    // Keep an icon rail when a full pane would crowd the content.
    return std::clamp(pane_open && width >= open_length + 320 ? open_length : compact_length,
                      0., width);
}

bool NavigationView::IsMenuEntry(Element* child) const {
    return child != title && child != toggle && child != search && child != footer &&
           child->visibility() != Visibility::Collapsed;
}

bool NavigationView::scroll_menu(double delta) {
    const double limit = std::max(0., menu_extent_ - (menu_bottom_ - menu_top_));
    const double next = std::clamp(offset_ + delta, 0., limit);
    if (offset_ == next) return false;
    offset_ = next;
    InvalidateRender(true);
    return true;
}

// Account for padding already supplied by a projected header panel.
static double HeaderInset(const Element& title, double width) {
    const auto* panel = dynamic_cast<const ChromedPanel*>(&title);
    const double padding = panel ? std::min(panel->padding().left, panel->padding().right) : 0.;
    return std::max(0., std::max(16., (width - 1000.) / 2) - padding);
}

Size NavigationView::MeasureOverride(Size available) {
    const auto children = Children();
    if (children.empty()) return {};
    const double pane = children.size() > 1 ? PaneWidth(available.width) : 0;
    const double header = title ? navigation_header : 0;
    const double width = available.width - pane;
    if (title) title->Measure({std::max(0., width - 2 * HeaderInset(*title, width)), header});
    if (toggle) toggle->Measure({48, 48});
    if (search) search->Measure({std::max(0., pane - 32),
        std::max(32., available.height - navigation_footer - 60)});
    if (footer) footer->Measure({std::max(0., pane - 8), 36});
    children.front()->Measure({width, std::max(0., available.height - header)});
    const Size body = children.front()->desired_size();
    double height = (search ? 92 : 0) + (footer ? navigation_footer : 0);
    for (size_t i = 1; i < children.size(); ++i) {
        if (!IsMenuEntry(children[i])) continue;
        children[i]->Measure({std::max(0., pane - 8), navigation_row});
        height += navigation_row;
    }
    return {body.width + pane, std::max(body.height + header, std::min(available.height, height))};
}

Size NavigationView::ArrangeOverride(Size size) {
    const auto children = Children();
    if (children.empty()) return size;
    pane_ = children.size() > 1 ? PaneWidth(size.width) : 0;
    const double header = title ? navigation_header : 0;
    const double width = std::max(0., size.width - pane_);
    const double inset = title ? HeaderInset(*title, width) : 0.;
    if (title) title->Arrange({pane_ + inset, 0, std::max(0., width - 2*inset), header});
    children.front()->Arrange({pane_, header, width, std::max(0., size.height - header)});
    const bool narrow = pane_ <= compact_length;
    if (toggle) toggle->Arrange({0, 0, std::min(48., pane_), 48});
    const double search_height = search && !narrow ? std::max(32., search->desired_size().height) : 32;
    if (search) search->Arrange({narrow ? 4. : 16., 48, std::max(0., pane_ - (narrow ? 8 : 32)), search_height});
    // The suggestion list is a popup. Only the search field consumes pane space.
    menu_top_ = search ? 92 : (toggle ? 48 : 0);
    menu_bottom_ = std::max(menu_top_, size.height - (footer ? navigation_footer : 0));
    menu_extent_ = 0;
    for (size_t i = 1; i < children.size(); ++i)
        if (IsMenuEntry(children[i])) menu_extent_ += navigation_row;
    offset_ = std::min(offset_, std::max(0., menu_extent_ - (menu_bottom_ - menu_top_)));
    const double row_width = std::max(0., pane_ - 8);
    double y = menu_top_ - offset_ + 2;
    for (size_t i = 1; i < children.size(); ++i) {
        auto* child = children[i];
        if (!IsMenuEntry(child)) continue;
        const double top = std::clamp(menu_top_ - y, 0., 36.);
        const double bottom = std::clamp(menu_bottom_ - y, top, 36.);
        child->set_visual_clip(VisualClip::Rectangle({0, top, row_width, bottom - top}));
        child->Arrange({4, y, row_width, 36});
        y += navigation_row;
    }
    if (footer) {
        footer->set_visual_clip(VisualClip::Rectangle({0, 0, row_width, 36}));
        footer->Arrange({4, menu_bottom_ + 14, row_width, 36});
    }
    return size;
}

NumberBox::NumberBox() : MuxContentControl("Microsoft.UI.Xaml.Controls.NumberBox") {
    set_background_brush(BrushValue::Themed({255, 61, 61, 61}, {255, 254, 254, 254}));
    set_chrome(4, BrushValue::Themed({255, 66, 66, 66}, {255, 216, 216, 216}));
    SetStyleValue(PaddingProperty(), Thickness{11, 0, 11, 0});
}

Size NumberBox::MeasureOverride(Size available) {
    const auto inset = padding();
    const double edges = inset.horizontal() + (up ? 14 : 0);
    Size desired{64, 32};
    for (auto* part : Children()) {
        if (part == up || part == down) {
            part->Measure({16, 10});
        } else {
            part->Measure({std::max(0., available.width - edges), available.height});
            desired.width = std::max(desired.width, edges + part->desired_size().width);
            desired.height = std::max(desired.height, inset.vertical() + part->desired_size().height);
        }
    }
    return desired;
}

Size NumberBox::ArrangeOverride(Size size) {
    const auto inset = padding();
    const double width = std::max(0., size.width - inset.horizontal() - (up ? 14 : 0));
    for (auto* part : Children()) {
        if (part == up || part == down) {
            part->Arrange({size.width - 22, size.height / 2 + (part == up ? -8. : -2.), 16, 10});
        } else {
            const Size text = part->desired_size();
            part->Arrange({inset.left, (size.height - text.height) / 2, std::min(width, text.width), text.height});
        }
    }
    return size;
}

}  // namespace openxaml
