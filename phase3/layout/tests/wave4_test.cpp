#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>

#include "advanced_controls.h"
#include "border.h"
#include "markup.h"
#include "text.h"

using namespace openxaml;

namespace {

// Not assert(): a condition here may carry the side effect the next line
// depends on, and NDEBUG would erase it along with the check.
void Check(bool condition, const char* what, int line) {
    if (condition) return;
    std::cerr << "wave4_test.cpp:" << line << ": CHECK failed: " << what << "\n";
    std::exit(1);
}

#define CHECK(condition) Check(static_cast<bool>(condition), #condition, __LINE__)

class FixedDesiredElement final : public Border {
public:
    explicit FixedDesiredElement(Size desired = {16.0, 16.0})
        : desired_(desired) {}
    std::string TypeName() const override { return "Test.FixedDesiredElement"; }

protected:
    Size MeasureOverride(Size) override { return desired_; }

private:
    Size desired_;
};

class TabViewItemHarness final : public TabViewItem {
public:
    explicit TabViewItemHarness(double width = 112.0)
        : header_({width, 16.0}), close_({14.0, 14.0}), icon_({16.0, 16.0}) {
        CHECK(AttachVisualChild(header_));
        CHECK(AttachVisualChild(close_));
        CHECK(AttachVisualChild(icon_));
    }
    ~TabViewItemHarness() override {
        DetachVisualChild(icon_);
        DetachVisualChild(close_);
        DetachVisualChild(header_);
    }
    std::vector<Element*> Children() const override {
        return {const_cast<FixedDesiredElement*>(&header_),
                const_cast<FixedDesiredElement*>(&close_),
                const_cast<FixedDesiredElement*>(&icon_)};
    }
    const FixedDesiredElement& header() const { return header_; }
    const FixedDesiredElement& close() const { return close_; }
    const FixedDesiredElement& icon() const { return icon_; }

private:
    FixedDesiredElement header_;
    FixedDesiredElement close_;
    FixedDesiredElement icon_;
};

class TabViewHarness final : public TabView {
public:
    ~TabViewHarness() override {
        for (auto& child : children_) DetachVisualChild(*child);
    }
    template<typename T, typename... Args>
    T* Add(Args... args) {
        auto child = std::make_unique<T>(args...);
        auto* pointer = child.get();
        CHECK(AttachVisualChild(*child));
        children_.push_back(std::move(child));
        return pointer;
    }
    TabViewItemHarness* AddTab(bool selected, double width = 112.0) {
        auto* item = Add<TabViewItemHarness>(width);
        item->set_selected(selected);
        return item;
    }
    std::vector<Element*> Children() const override {
        std::vector<Element*> children;
        for (const auto& child : children_) children.push_back(child.get());
        return children;
    }
    void Layout(double width) {
        Measure({width, 32.0});
        Arrange({0.0, 0.0, width, 32.0});
    }
private:
    std::vector<std::unique_ptr<Element>> children_;
};

void VirtualizationAndSelection() {
    ListView list;
    list.set_item_extent(32.0);
    list.set_cache_length(1);
    list.SetViewport(64.0, 64.0);
    list.SetItems(100, [](size_t index) {
        auto item = std::make_unique<Border>();
        item->set_width(static_cast<double>(index + 1));
        return item;
    });
    CHECK((list.RealizedRange() == std::make_pair<size_t, size_t>(1, 5)));
    CHECK(list.ContainerFromIndex(0) == nullptr);
    CHECK(list.ContainerFromIndex(2) != nullptr);
    list.Measure({200.0, 64.0});
    list.Arrange({0.0, 0.0, 200.0, 64.0});
    CHECK(list.ContainerFromIndex(2)->layout_slot().y == 0.0);

    int notifications = 0;
    list.SetSelectionChanged([&](const std::vector<size_t>&) { ++notifications; });
    list.set_selection_mode(SelectionMode::Multiple);
    CHECK(list.Select(2));
    CHECK(list.Select(3, true));
    CHECK((list.selected_indices() == std::vector<size_t>{2, 3}));
    CHECK(notifications >= 2);
}

void NavigationJournal() {
    Frame frame;
    frame.RegisterPage("First", [](const PropertyValue&) {
        auto page = std::make_unique<Page>();
        auto content = std::make_unique<Border>();
        content->set_width(10.0);
        page->SetContent(std::move(content));
        return page;
    });
    frame.RegisterPage("Second", [](const PropertyValue&) {
        return std::make_unique<Page>();
    });
    CHECK(frame.Navigate("First", std::string("one")));
    CHECK(frame.Navigate("Second", std::string("two")));
    CHECK(frame.CanGoBack());
    CHECK(frame.GoBack());
    CHECK(frame.CurrentEntry()->page_type == "First");
    CHECK(frame.CanGoForward());
    CHECK(frame.GoForward());
    CHECK(frame.CurrentEntry()->page_type == "Second");
}

void PageContentAlwaysUsesThePageBounds() {
    Page page;
    auto content = std::make_unique<Border>();
    Border* const content_pointer = content.get();
    page.SetContent(std::move(content));

    page.Measure({320.0, 200.0});
    CHECK(content_pointer->desired_size().width == 0.0);
    CHECK(content_pointer->desired_size().height == 0.0);

    page.Arrange({0.0, 0.0, 320.0, 200.0});
    CHECK(content_pointer->layout_slot().x == 0.0);
    CHECK(content_pointer->layout_slot().y == 0.0);
    CHECK(content_pointer->layout_slot().width == 320.0);
    CHECK(content_pointer->layout_slot().height == 200.0);
    CHECK(content_pointer->render_size().width == 320.0);
    CHECK(content_pointer->render_size().height == 200.0);
}

void UserControlContentAlwaysUsesTheControlBounds() {
    UserControl control;
    auto content = std::make_unique<FixedDesiredElement>();
    FixedDesiredElement* const content_pointer = content.get();
    control.SetContent(std::move(content));

    control.Measure({320.0, 200.0});
    CHECK(content_pointer->desired_size().width == 16.0);
    CHECK(content_pointer->desired_size().height == 16.0);

    control.Arrange({0.0, 0.0, 320.0, 200.0});
    CHECK(content_pointer->layout_slot().x == 0.0);
    CHECK(content_pointer->layout_slot().y == 0.0);
    CHECK(content_pointer->layout_slot().width == 320.0);
    CHECK(content_pointer->layout_slot().height == 200.0);
    CHECK(content_pointer->render_size().width == 320.0);
    CHECK(content_pointer->render_size().height == 200.0);
}

void NavigationViewContentAlwaysUsesTheControlBounds() {
    NavigationView navigation;
    auto content = std::make_unique<FixedDesiredElement>();
    FixedDesiredElement* const content_pointer = content.get();
    navigation.SetContent(std::move(content));

    navigation.Measure({1129.0, 635.0});
    CHECK(content_pointer->desired_size().width == 16.0);
    CHECK(content_pointer->desired_size().height == 16.0);

    navigation.Arrange({0.0, 0.0, 1129.0, 635.0});
    CHECK(content_pointer->layout_slot().x == 0.0);
    CHECK(content_pointer->layout_slot().y == 0.0);
    CHECK(content_pointer->render_size().width == 1129.0);
    CHECK(content_pointer->render_size().height == 635.0);
}

void PopupFlyoutAndMuxc() {
    Border placement;
    Flyout flyout;
    flyout.SetContent(std::make_unique<Border>());
    int events = 0;
    flyout.SetOpening([&] { ++events; });
    flyout.SetOpened([&] { ++events; });
    flyout.SetClosing([&] { ++events; });
    flyout.SetClosed([&] { ++events; });
    flyout.ShowAt(placement);
    CHECK(flyout.is_open());
    CHECK(flyout.placement_target() == &placement);
    flyout.Hide();
    CHECK(!flyout.is_open());
    CHECK(events == 4);

    NavigationView navigation;
    NumberBox number;
    TeachingTip tip;
    CHECK(navigation.TypeName() == "Microsoft.UI.Xaml.Controls.NavigationView");
    CHECK(number.TypeName() == "Microsoft.UI.Xaml.Controls.NumberBox");
    CHECK(tip.TypeName() == "Microsoft.UI.Xaml.Controls.TeachingTip");
}

void TabViewLaysOutItsItemCollection() {
    TabViewHarness row;
    TabViewItem* const first = row.AddTab(true);
    TabViewItem* const second = row.AddTab(false);

    row.Layout(500.0);
    CHECK(row.width_mode() == TabViewWidthMode::Equal);
    CHECK(row.desired_size().width == 494.0);
    CHECK(row.desired_size().height == 32.0);
    CHECK(first->layout_slot().x == 4.0);
    CHECK(first->layout_slot().width == 248.0);
    CHECK(second->layout_slot().x == 248.0);
    CHECK(second->layout_slot().width == 240.0);
    CHECK(first->selected());
    CHECK(!second->selected());

    row.Layout(314.0);
    CHECK(first->layout_slot().width == 158.0);
    CHECK(second->layout_slot().width == 150.0);
    CHECK(second->layout_slot().x == 158.0);
    CHECK(second->render_size().width == 150.0);

    int closes = 0;
    first->SetCloseRequested([&] { ++closes; });
    first->RequestClose();
    CHECK(closes == 1);
}

void TabViewModeAndSelectionChangesRelayoutTheStrip() {
    TabViewHarness row;
    auto* workspace = row.Add<FixedDesiredElement>(Size{24, 24});
    auto* first = row.AddTab(false);
    auto* second = row.AddTab(true, 56.0);
    auto* footer = row.Add<FixedDesiredElement>(Size{63, 24});
    row.Layout(399);
    CHECK(first->layout_slot().x == 30);
    CHECK(first->layout_slot().width == 150);
    CHECK(footer->layout_slot().x == 336);

    workspace->set_visibility(Visibility::Collapsed);
    row.set_width_mode(TabViewWidthMode::SizeToContent);
    row.Layout(1000);
    CHECK(first->layout_slot().x == 8);
    CHECK(first->layout_slot().width == 188);
    CHECK(second->layout_slot().x == 192);
    CHECK(second->layout_slot().width == 140);
    CHECK(footer->layout_slot().x == 334);
    CHECK(row.desired_size().width == 397);

    row.set_width_mode(TabViewWidthMode::Compact);
    row.Layout(1000);
    CHECK(first->header().layout_slot().width == 0);
    CHECK(first->layout_slot().width == 66);
    CHECK(second->layout_slot().x == 70);
    CHECK(second->header().layout_slot().width > 0);
    CHECK(second->header().GetInt(TextWeightProperty()) == 600);
    CHECK(first->header().GetInt(TextWeightProperty()) == 400);
    CHECK(footer->layout_slot().x == 212);

    first->set_selected(true);
    second->set_selected(false);
    row.Layout(1000);
    CHECK(first->layout_slot().width == 196);
    CHECK(first->header().layout_slot().width > 0);
    CHECK(second->header().layout_slot().width == 0);
    CHECK(second->header().GetInt(TextWeightProperty()) == 400);
    CHECK(second->layout_slot().x == 196);
    CHECK(second->layout_slot().width == 66);
    row.set_width_mode(TabViewWidthMode::Equal);
    second->set_visibility(Visibility::Collapsed);
    row.Layout(1000);
    CHECK(first->layout_slot().width == 248);
    CHECK(footer->layout_slot().x == 254);
    CHECK(row.desired_size().width == 317);
}

void ContentSizedTabClipsArcsWhenRoundingDown() {
    FontMetrics metrics;
    metrics.units_per_em = 1000;
    metrics.ascender = 800;
    metrics.descender = -200;
    metrics.advances['a'] = 505;
    metrics.advances['b'] = 520;
    FontLibrary::Default().Add("TabTestFont", metrics);

    TabViewHarness row;
    auto* tab = row.Add<TabViewItem>();
    auto label = std::make_unique<TextBlock>();
    auto* title = label.get();
    label->set_font_family("TabTestFont");
    label->set_font_size(10);
    label->set_text_from_property(true);
    label->set_text("aaaa");
    tab->SetContent(std::move(label));
    tab->set_selected(true);
    row.set_width_mode(TabViewWidthMode::SizeToContent);
    row.Layout(500);
    // 20.2 DIPs of text and 18 of chrome. The enclosing text pixel
    // remains intact even when the tab clips to its 38-DIP slot.
    CHECK(title->desired_size().width == 21);
    CHECK(tab->layout_slot().x == 8);
    CHECK(tab->layout_slot().width == 38);
    CHECK(tab->overhang() == 0);

    title->set_text("bbbb");
    row.Layout(500);
    CHECK(title->desired_size().width == 21);
    CHECK(tab->layout_slot().x == 4);
    CHECK(tab->layout_slot().width == 39 + 8);
    CHECK(tab->overhang() == 4);

    title->set_text("aaaa");
    row.set_width_mode(TabViewWidthMode::Equal);
    row.Layout(500);
    CHECK(tab->layout_slot().width == 248);
    CHECK(tab->overhang() == 4);
}

void TabViewItemMeasuresAndArrangesItsCloseAffordance() {
    TabViewItemHarness item;
    item.Measure({500.0, 32.0});
    CHECK(item.desired_size().width == 188.0);
    CHECK(item.close().has_layout_storage());
    CHECK(item.icon().has_layout_storage());

    item.Arrange({0.0, 0.0, item.desired_size().width, 32.0});
    CHECK(item.header().layout_slot().x == 35.0);
    CHECK(item.header().layout_slot().width == 112.0);
    CHECK(item.close().layout_slot().x == 151.0);
    CHECK(item.close().layout_slot().width == 32.0);
    CHECK(item.close().render_size().width == 32.0);
    CHECK(item.close().render_size().height == 24.0);
    CHECK(item.icon().layout_slot().x == 9.0);
    CHECK(item.icon().layout_slot().y == 8.0);
    CHECK(item.icon().render_size().width == 16.0);
    CHECK(item.icon().render_size().height == 16.0);
}

void ControlMarkup() {
    std::unique_ptr<Element> page = LoadMarkup("<Page><Border Width=\"20\"/></Page>");
    CHECK(page->TypeName() == "Windows.UI.Xaml.Controls.Page");
    CHECK(page->Children().size() == 1);

    std::unique_ptr<Element> list = LoadMarkup(
        "<ListView><Border Height=\"10\"/><Border Height=\"10\"/></ListView>");
    auto* items = dynamic_cast<ListView*>(list.get());
    CHECK(items != nullptr);
    CHECK(items->item_count() == 2);
    CHECK(items->ContainerFromIndex(0) != nullptr);

    std::unique_ptr<Element> mux = LoadMarkup(
        "<NavigationView><Border Width=\"30\"/></NavigationView>");
    CHECK(mux->TypeName() == "Microsoft.UI.Xaml.Controls.NavigationView");
    CHECK(mux->Children().size() == 1);
}

}  // namespace

int main() {
    VirtualizationAndSelection();
    NavigationJournal();
    PageContentAlwaysUsesThePageBounds();
    UserControlContentAlwaysUsesTheControlBounds();
    NavigationViewContentAlwaysUsesTheControlBounds();
    PopupFlyoutAndMuxc();
    TabViewLaysOutItsItemCollection();
    TabViewModeAndSelectionChangesRelayoutTheStrip();
    TabViewItemMeasuresAndArrangesItsCloseAffordance();
    ContentSizedTabClipsArcsWhenRoundingDown();
    ControlMarkup();
}
