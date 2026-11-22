#pragma once

using namespace sf;

#include "ui/new/WidgetT.h"

class GButton : public WidgetT<GButton> {
public:
    enum class Type { Empty, Text, Image, TextImage };

    explicit GButton(Type type = Type::Text);

    const char* kind() const override;

    bool handleEvent(const sf::Event& e) override;
    void draw(sf::RenderTarget& t) override;

protected:
    sf::Vector2f measureContent(sf::Vector2f avail) override;
    void arrangeChildren(sf::FloatRect inner) override;

private:
    Type b_type;
};