#pragma once

using namespace sf;

#include "ui/widgets/WidgetT.h"

// Box: the only layout container.
// Arranges children next to each other (Row) or one below another (Column), supports:
//  - justify: distribution along the main axis (Start / Center / End / SpaceBetween / SpaceAround)
//  - align:   alignment along the cross axis (Start / Center / End / Stretch)
//  - gap:     spacing between children
//  - background: background color
//  - blockInput: "consumes" mouse events over itself (for windows and overlays)
namespace ui
{
    class Box : public WidgetT<Box> {
    public:
        enum class Dir { Row, Column };

        explicit Box(Dir dir = Dir::Column);

        const char* kind() const override;

        Box& justify(Justify j);
        Box& align(Align a);
        Box& gap(float g);
        Box& background(sf::Color c);
        Box& blockInput(bool b);

        bool handleEvent(const sf::Event& e) override;
        void draw(sf::RenderTarget& t) override;

    protected:
        // measure: sum of children along the main axis + maximum across the cross axis
        sf::Vector2f measureContent(sf::Vector2f avail) override;

        // arrange: flexbox-lite (Fill distributes the remaining space, justify positions children, align adjusts their alignment)
        void arrangeChildren(sf::FloatRect inner) override;

    private:
        Dir m_dir;
        Justify m_justify = Justify::Start;
        Align m_align = Align::Stretch;
        float m_gap = 0.f;
        sf::Color m_bg = sf::Color::Transparent;
        bool m_block = false;
    };
}