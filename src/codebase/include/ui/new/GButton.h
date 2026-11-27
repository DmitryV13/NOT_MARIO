#pragma once

using namespace sf;

#include "ui/new/WidgetT.h"


// Button whose "type" is defined by its content:
//   nothing set          -> just a colored rectangle
//   text(...)            -> text button
//   img(...)             -> icon button
//   text(...) + img(...) -> icon + text, placement set by iconPosition(...)
//
// Resources (font, texture) are тще owned by the button: they must outlive it.
class GButton : public WidgetT<GButton> {
public:
    enum class IconPos { Left, Right, Top, Bottom };

    GButton();

    const char* kind() const override { return "GButton"; }

    // Call once at startup so text() doesn't need a font every time.
    static void setDefaultFont(const sf::Font& font);

    // font == nullptr -> the default font is used
    GButton& text(const std::string& str, unsigned size = 20, const sf::Font* font = nullptr);
    GButton& textColor(sf::Color c);
    GButton& img(const sf::Texture& texture);
    GButton& iconSize(sf::Vector2f size);
    GButton& iconPosition(IconPos pos);
    // space between icon and text
    GButton& gap(float g);

    GButton& background(sf::Color c);
    GButton& colors(sf::Color normal, sf::Color hover, sf::Color pressed);
    GButton& borderRadius(float r);
    GButton& border(float thickness, sf::Color color = sf::Color::Black);
    GButton& hoverTextOutline(bool enabled, float thickness = 1.f, sf::Color color = sf::Color::Black);

    GButton& onClick(std::function<void()> cb);

    bool handleEvent(const sf::Event& e) override;
    void draw(sf::RenderTarget& t) override;
    void arrange(sf::FloatRect r) override;

protected:
    sf::Vector2f measureContent(sf::Vector2f avail) override;

private:
    sf::Vector2f textExtent() const;
    sf::Vector2f iconExtent() const;
    // icon + gap + text, as one group
    sf::Vector2f contentSize() const;
    void applyIconScale();
    // positions icon and text inside m_rect
    void layoutContent();
    // rounded rectangle for the background
    void rebuildShape();
    void updateTextOutline();
    sf::Color currentColor() const;

    static inline const sf::Font* s_defaultFont = nullptr;

    std::optional<sf::Text> m_text;
    std::optional<sf::Sprite> m_icon;

    sf::Vector2f m_iconSize{ 0.f, 0.f };
    IconPos m_iconPlacement = IconPos::Left;
    float m_gap = 6.f;
    sf::Color m_textColor = sf::Color::White;

    sf::Color m_bg;
    sf::Color m_hoverBg;
    sf::Color m_pressedBg;
    float m_radius = 0.f;
    sf::ConvexShape m_shape;

    float m_borderThickness = 0.f;
    sf::Color m_borderColor = sf::Color::Black;

    bool m_hoverOutline = false;
    float m_hoverOutlineThickness = 1.f;
    sf::Color m_hoverOutlineColor = sf::Color::Black;

    bool m_hover = false;
    bool m_down = false;
    std::function<void()> m_onClick;
};
