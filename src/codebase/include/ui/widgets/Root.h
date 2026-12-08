#pragma once

using namespace sf;

#include "ui/widgets/WidgetT.h"   

// Root of the UI tree: layers are stacked on top of each other, each layer receives its own desired size + margin.
// Child order determines drawing order (last child is on top); events are processed in reverse order.
namespace ui
{
    class Root : public WidgetT<Root> {
    public:
        const char* kind() const override { return "Root"; }

        // measure + arrange from the root, then reset the dirty flag. The only place where it is reset.
        void updateLayout(sf::Vector2f size);

        // Structural changes to the root. Call only between tree traversals (via UIManager::post).
        // Bring a layer to the front.
        void bringToFront(Widget* w);
        void sendToBack(Widget* w);     // make the layer the lowest one (drawn first, under everything)
        // Remove a layer along with its entire subtree.
        void remove(Widget* w);

    protected:
        sf::Vector2f measureContent(sf::Vector2f avail) override;
        void arrangeChildren(sf::FloatRect inner) override;
    };
}