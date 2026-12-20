#ifndef OPENXAML_SETTINGS_ROW_H
#define OPENXAML_SETTINGS_ROW_H

#include "border.h"
#include "text.h"

namespace openxaml {

// The Settings editor has two presenter shapes. Plain rows keep the editor
// next to the description. Expanders put a preview there and move the editor
// below the header. All offsets are local DIPs, including the hit-test edge.
class SettingsRow {
public:
    SettingsRow();
    TextBlock header, help, preview, chevron;
    Border divider;
    bool expandable = false;
    bool expanded = false;
    bool show_content() const { return !expandable || expanded; }
    double header_height() const { return header_height_; }
    Size Measure(Element* editor, Size available);
    void Arrange(Element* editor, Size size);

private:
    double header_height_ = 0;
    bool stacked_ = false;
};

}  // namespace openxaml

#endif
