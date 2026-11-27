#pragma once

using namespace sf;

#include "ui/new/WidgetT.h"
#include "ui/new/RoundedRect.h"

// Separator: a plain line.
//
// Sizes (the usual layout rules apply, nothing special is needed):
//   - along the line: in a column a horizontal separator fills the width, in a row a vertical one
//     fills the height (the parent's "Stretch"); otherwise it is 100 px long;
//     length(...) fixes the length.
//   - across the line: the thickness.
//
// The line is centered inside the widget, so it keeps its thickness even when the widget is bigger.
// The separator doesn't react to events (clicks pass through).
class GSeparator : public WidgetT<GSeparator> {
public:
    enum class Orientation { Horizontal, Vertical };

    GSeparator();

    const char* kind() const override { return "GSeparator"; }

    GSeparator& orientation(Orientation o);                  // default: Horizontal

    // Fixed length in pixels (sets the width of a horizontal / the height of a vertical separator).
    // Without it the length comes from the parent (see above).
    GSeparator& length(float len);

    GSeparator& thickness(float t);                          // default: 2
    GSeparator& color(sf::Color c);                          // default: light gray
    GSeparator& borderRadius(float r);                       // default: 0 (square ends); thickness/2 or more = fully round

    void draw(sf::RenderTarget& t) override;
    void arrange(sf::FloatRect r) override;

protected:
    sf::Vector2f measureContent(sf::Vector2f availInner) override;

private:
    void applyLength();                                      // maps length() to the width or the height
    void rebuildShape();

    Orientation m_orientation = Orientation::Horizontal;
    float m_length = 0.f;
    bool m_hasLength = false;
    float m_thickness = 2.f;
    sf::Color m_color{ 160, 160, 160 };
    float m_radius = 0.f;
    sf::ConvexShape m_shape;
};