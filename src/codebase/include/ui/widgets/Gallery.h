#pragma once

using namespace sf;

#include "ui/widgets/WidgetT.h"
#include "ui/widgets/Image.h"

// Shows ONE of its children at a time (images, pages ...).
//
// The children are normal widgets in the tree (add them with add<...>() or addImage()), so they have a
// parent, ids and ownership like everything else. Every child gets the WHOLE area of the gallery.
// Only the current child is drawn, updated and receives events; the others just wait.
namespace ui
{
    class Gallery : public WidgetT<Gallery> {
    public:
        Gallery() = default;

        const char* kind() const override { return "Gallery"; }

        // Adds a Image as a child and returns it, so it can be configured (fit, region, animation ...):
        //     gallery.addImage(texture).fit(Image::Fit::Cover);
        Image& addImage(const sf::Texture& texture);

        void nextImg();                                  // wraps around to the first one
        void previousImg();                              // wraps around to the last one
        void imgAt(int i);                               // ignored when i is out of range

        int index() const { return m_index; }
        int count() const { return static_cast<int>(m_children.size()); }

        bool handleEvent(const sf::Event& e) override;
        void update(float dt) override;
        void draw(sf::RenderTarget& t) override;

    protected:
        sf::Vector2f measureContent(sf::Vector2f availInner) override;
        void arrangeChildren(sf::FloatRect inner) override;

    private:
        Widget* current() const;                         // nullptr when there are no children

        int m_index = 0;
    };
}