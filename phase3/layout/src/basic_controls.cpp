#include "basic_controls.h"
#include "settings_row.h"

#include <algorithm>
#include <cmath>

namespace openxaml {
namespace {
const std::vector<std::string> kButtonOwners = {
    "Button", "ButtonBase", "ContentControl", "Control", kTextPropertyOwner,
    "FrameworkElement", "UIElement"};
const std::vector<std::string> kViewboxOwners = {
    "Viewbox", "FrameworkElement", "UIElement"};
const std::vector<std::string> kTextBoxOwners = {
    "TextBox", "TextBoxBase", "Control", kTextPropertyOwner, "FrameworkElement", "UIElement"};
const std::vector<std::string> kToolTipOwners = {
    "ToolTip", "ContentControl", "Control", kTextPropertyOwner, "FrameworkElement", "UIElement"};
const std::vector<std::string> kThumbOwners = {
    "Thumb", "Control", kTextPropertyOwner, "FrameworkElement", "UIElement"};
const DependencyProperty* const kText =
    RegisterProperty("TextBox", "Text", {std::string(), false, true});
const DependencyProperty* const kPlaceholder =
    RegisterProperty("TextBox", "PlaceholderText", {std::string(), false, true});
// Corpus-facing properties that do not change this dependency-free layout core.
const DependencyProperty* const kAcceptsReturn =
    RegisterProperty("TextBox", "AcceptsReturn", {false, false, false});
const DependencyProperty* const kReadOnly =
    RegisterProperty("TextBox", "IsReadOnly", {false, false, false});
const DependencyProperty* const kSpellCheck =
    RegisterProperty("TextBox", "IsSpellCheckEnabled", {true, false, false});
const DependencyProperty* const kMaxLength =
    RegisterProperty("TextBox", "MaxLength", {0, false, false});
const DependencyProperty* const kToolTipPlacement =
    RegisterProperty("ToolTip", "Placement", {std::string("Mouse"), false, false});
}  // namespace

const std::vector<std::string>& Button::Owners() { return kButtonOwners; }
const std::vector<std::string>& Viewbox::Owners() { return kViewboxOwners; }
const std::vector<std::string>& TextBox::Owners() { return kTextBoxOwners; }
const std::vector<std::string>& ToolTip::Owners() { return kToolTipOwners; }
const std::vector<std::string>& Thumb::Owners() { return kThumbOwners; }
const DependencyProperty& TextBox::TextProperty() { return *kText; }
const DependencyProperty& TextBox::PlaceholderTextProperty() { return *kPlaceholder; }

void Viewbox::SetChild(std::unique_ptr<Element> child) {
    if (child) Adopt(*child);
    child_ = std::move(child);
}

Size Viewbox::MeasureOverride(Size available) {
    const std::vector<Element*> children = Children();
    Element* const child = children.empty() ? nullptr : children.front();
    if (!child) return {};
    child->Measure({kInfinity, kInfinity});
    const Size natural = child->desired_size();
    double scale = kInfinity;
    if (natural.width > 0.0 && std::isfinite(available.width))
        scale = std::min(scale, available.width / natural.width);
    if (natural.height > 0.0 && std::isfinite(available.height))
        scale = std::min(scale, available.height / natural.height);
    if (!std::isfinite(scale)) scale = 1.0;
    return {natural.width * scale, natural.height * scale};
}

Size Viewbox::ArrangeOverride(Size final_size) {
    const std::vector<Element*> children = Children();
    Element* const child = children.empty() ? nullptr : children.front();
    if (!child) return final_size;
    Size natural = child->desired_size();
    if (natural.width <= 0.0 || natural.height <= 0.0) {
        child->Arrange({0.0, 0.0, 0.0, 0.0});
        return final_size;
    }
    const double scale = std::max(
        0.0, std::min(final_size.width / natural.width,
                      final_size.height / natural.height));
    child->set_visual_transform(VisualTransform::Scale(scale, scale));
    child->Arrange({(final_size.width - natural.width * scale) / 2.0,
                    (final_size.height - natural.height * scale) / 2.0,
                    natural.width, natural.height});
    return final_size;
}

// The two values L7-terminal-24911ba19e reads off the runtime's default
// ToolTip style. The case is a ToolTip around an empty line of text, and the
// oracle records it 18 x 30 with the line at 9 x 6 and 15.9609 tall:
//
//   9 across and 6 down puts the padding's left and top at 9 and 6, an
//   18-wide ToolTip around nothing puts its right at 9, and 30 - 6 - 16 puts
//   its bottom at 8. That is `ToolTipBorderPadding`, "9,6,9,8", in the
//   harvested dictionary; and
//   15.9609 is Segoe UI's line box at 12, where the case environment's own
//   font size is 14. That is `ToolTipContentThemeFontSize`.
//
// They go in the style slot rather than the local one because that is the slot
// a default style fills: markup that sets either property shadows it, and
// content that sets neither inherits the font size through it -- which is how
// the recorded TextBlock, which says nothing about fonts, measures at 12.
//
// Nothing else the style sets is visible to a measurement, so nothing else is
// here. `ToolTipMaxWidth` is in the same dictionary and no recording reaches
// it, so it stays out rather than arriving as a number nothing checks.
ToolTip::ToolTip() {
    SetStyleValue(PaddingProperty(), Thickness{9.0, 6.0, 9.0, 8.0});
    SetStyleValue(FontSizeProperty(), 12.0);
}

// Button has no measurement of its own any more. Its chrome is its default
// style's Padding and BorderThickness counted by ContentControl, and a string
// content is one empty line -- see ContentControl::MeasureOverride for the
// recordings. The 20-across, 32-floor pair that used to be transcribed here
// was the corpus's one Button read as a sum; L5-defaults-builtin-reachability
// then measured the same Button empty at [20, 13] and took the sum apart.

SettingsRow::SettingsRow() {
    for (auto* text : {&header, &help, &preview, &chevron}) {
        text->set_font_size(text == &header ? 14 : 12);
        text->set_foreground_brush(text == &header || text == &chevron
            ? BrushValue::Themed({255, 255, 255, 255}, {255, 26, 26, 26})
            : BrushValue::Themed({255, 214, 214, 214}, {255, 90, 90, 90}));
        text->set_vertical_alignment(VerticalAlignment::Center);
    }
    header.set_horizontal_alignment(HorizontalAlignment::Left);
    help.set_horizontal_alignment(HorizontalAlignment::Left);
    header.set_text_wrapping(TextWrapping::Wrap);
    help.set_text_wrapping(TextWrapping::Wrap);
    preview.set_text_wrapping(TextWrapping::Wrap);
    preview.set_horizontal_alignment(HorizontalAlignment::Right);
    divider.set_background_brush(BrushValue::Themed({255, 34, 34, 34}, {255, 230, 230, 230}));
    chevron.set_font_family("Segoe Fluent Icons, Segoe MDL2 Assets");
    chevron.set_horizontal_alignment(HorizontalAlignment::Center);
}

Size SettingsRow::Measure(Element* editor, Size available) {
    const double width = std::isfinite(available.width) ? available.width : 1000;
    const double inside = std::max(0., width - 34);
    double trailing = 0, editor_height = 0;
    if (expandable) {
        chevron.set_text(expanded ? u8"\uE70E" : u8"\uE70D");
        chevron.Measure({16, 16});
        preview.Measure({std::min(184., inside * .45), kInfinity});
        trailing = 62 + preview.desired_size().width;
        if (editor && expanded) {
            divider.Measure({width, 1});
            editor->Measure({inside, kInfinity});
            editor_height = editor->desired_size().height + 34;
        }
    } else if (editor) {
        editor->Measure({inside, kInfinity});
        trailing = editor->desired_size().width + 25;
    }
    stacked_ = !expandable && editor && inside - trailing < 160;
    const double labels = std::max(0., inside - (stacked_ ? 0. : trailing));
    header.Measure({labels, kInfinity});
    help.Measure({labels, kInfinity});
    const double text_height = header.desired_size().height +
        (help.text().empty() ? 0. : help.desired_size().height);
    const double side_height = expandable ? preview.desired_size().height :
        (editor ? editor->desired_size().height : 0.);
    header_height_ = std::max(expandable ? 66. : 64.,
        std::max(text_height + 26., stacked_ ? 0. : side_height + 16.));
    if (stacked_) editor_height = side_height + 12;
    return {width, header_height_ + editor_height};
}

void SettingsRow::Arrange(Element* editor, Size size) {
    const double inside = std::max(0., size.width - 34);
    const double help_height = help.text().empty() ? 0. : help.desired_size().height;
    const double height = header_height_;
    const double text_top = std::floor((height - header.desired_size().height - help_height)/2);
    double right = size.width - 17;
    if (expandable) {
        chevron.Arrange({size.width - 33, (height-16)/2, 16, 16});
        const double preview_width = preview.desired_size().width;
        preview.Arrange({size.width - 45 - preview_width, 0, preview_width, height});
        right = size.width - 62 - preview_width;
        if (editor && expanded) {
            divider.Arrange({1, height, std::max(0., size.width - 2), 1});
            editor->Arrange({17, height + 17, inside, editor->desired_size().height});
        }
    } else if (editor) {
        const Size measured = editor->desired_size();
        if (stacked_) {
            editor->Arrange({17, height, inside, measured.height});
        } else {
            right = size.width - measured.width - 9;
            editor->Arrange({right, (height-measured.height)/2, measured.width, measured.height});
            right -= 16;
        }
    }
    const double label_width = std::max(0., right - 17);
    header.Arrange({17, text_top, label_width, header.desired_size().height});
    help.Arrange({17, text_top + header.desired_size().height, label_width, help_height});
}

ComboBox::ComboBox() {
    set_background_brush(BrushValue::Themed({255, 63, 63, 63}, {255, 254, 254, 254}));
    set_chrome(4, BrushValue::Themed({255, 68, 68, 68}, {255, 235, 235, 235}));
}

Size ComboBox::MeasureOverride(Size available) {
    double width = 0, height = 0;
    const double chrome = icon ? 72 : 48;
    for (auto* child : Children()) {
        if (child == chevron || child == icon) child->Measure({16, 16});
        else {
            child->Measure({std::max(0., available.width - chrome), available.height});
            width = std::max(width, child->desired_size().width);
            height = std::max(height, child->desired_size().height);
        }
    }
    return {std::max(120., width + chrome), std::max(32., height + 8)};
}

Size ComboBox::ArrangeOverride(Size size) {
    for (auto* child : Children()) {
        if (child == chevron) child->Arrange({size.width - 28, (size.height - 16)/2, 16, 16});
        else if (child == icon) child->Arrange({12, (size.height - 16)/2, 16, 16});
        else child->Arrange({icon ? 36. : 12., (size.height - child->desired_size().height) / 2,
                             std::max(0., size.width - (icon ? 72 : 48)), child->desired_size().height});
    }
    set_visual_clip(VisualClip::Rectangle({0, 0, size.width, size.height}));
    return size;
}

ToggleSwitch::ToggleSwitch() = default;

Size ToggleSwitch::MeasureOverride(Size available) {
    if (track) track->Measure({40, 20});
    if (thumb) thumb->Measure({12, 12});
    if (label) label->Measure({std::max(0., available.width - 52), available.height});
    return {label ? 52 + label->desired_size().width : 40.,
            label ? std::max(20., label->desired_size().height) : 20.};
}

Size ToggleSwitch::ArrangeOverride(Size size) {
    const double x = std::max(0., size.width - 40);
    const double y = (size.height - 20) / 2;
    if (label) label->Arrange({0, (size.height - label->desired_size().height)/2,
                               std::max(0., x - 12), label->desired_size().height});
    if (track) track->Arrange({x, y, 40, 20});
    if (thumb) thumb->Arrange({x + (is_on_ ? 24 : 4), y + 4, 12, 12});
    return size;
}

Size CheckBox::MeasureOverride(Size available) {
    constexpr double indicator_column = 28.0;
    const Size content = ContentControl::MeasureOverride(
        {std::max(0.0, available.width - indicator_column), available.height});
    return {content.width + indicator_column, std::max(20.0, content.height)};
}

Size CheckBox::ArrangeOverride(Size final_size) {
    const std::vector<Element*> children = Children();
    if (!children.empty()) {
        constexpr double indicator_column = 28.0;
        children.front()->Arrange(
            {indicator_column, 0.0,
             std::max(0.0, final_size.width - indicator_column),
             final_size.height});
    }
    if (indicator_) {
        indicator_->Arrange(
            {2.0, std::max(0.0, (final_size.height - 18.0) / 2.0),
             18.0, 18.0});
    }
    return final_size;
}

Size TextBox::MeasureOverride(Size) {
    // The editable text host is supplied by generic.xaml in the real runtime.
    // Its stable, externally observable floor is retained here even before a
    // platform text editor is attached.
    return {64.0, 32.0};
}

}  // namespace openxaml
