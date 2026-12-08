#pragma once

using namespace sf;

#include "ui/widgets/Image.h"
#include "ui/widgets/WidgetT.h"

// Button whose "type" is defined by its content:
//   nothing set          -> just a colored rectangle
//   text(...)            -> text button
//   img(...)             -> icon button
//   text(...) + img(...) -> icon + text, placement set by iconPosition(...)
//
// Resources (font, texture) are NOT owned by the button: they must outlive it.
namespace ui
{
    class Button : public WidgetT<Button> {
    public:
        enum class IconPos { Left, Right, Top, Bottom };    // where the icon is relative to the text

        Button();

        const char* kind() const override { return "Button"; }

        // ---------- resources ----------
        // Call once at startup so text() doesn't need a font every time.
        static void setDefaultFont(const sf::Font& font);

        // ---------- content ----------
        // font == nullptr -> the default font is used
        Button& text(const std::string& str, unsigned size = 20, const sf::Font* font = nullptr);
        Button& textColor(sf::Color c);
        Button& img(const sf::Texture& texture);            // by const reference! (see .cpp)
        Button& iconSize(sf::Vector2f size);                // {0, 0} = natural texture size
        Button& iconPosition(IconPos pos);
        // The icon is a Image CHILD of the button (nullptr until img() is called). Use it for everything
        // Image can do: region() (atlas), animation, fit(), tint(), scale() ...
        Image* icon() const { return m_icon; }
        Button& gap(float g);                               // space between icon and text

        // ---------- look ----------
        Button& background(sf::Color c);                    // hover / pressed colors are derived from it
        Button& colors(sf::Color normal, sf::Color hover, sf::Color pressed);
        Button& borderRadius(float r);

        // Border around the button. Drawn INSIDE the button rectangle, so the button size doesn't change.
        // thickness <= 0 disables the border (default: disabled).
        Button& border(float thickness, sf::Color color = sf::Color::Black);

        // Outline around the text while the mouse is over the button.
        // enabled == false turns it off (default: disabled).
        Button& hoverTextOutline(bool enabled, float thickness = 1.f,
            sf::Color color = sf::Color::Black);

        // ---------- behaviour ----------
        Button& onClick(std::function<void()> cb);
        Button& onHover(std::function<void()> cb);

        bool handleEvent(const sf::Event& e) override;
        void draw(sf::RenderTarget& t) override;
        void arrange(sf::FloatRect r) override;              // no child widgets, so we override arrange itself

    protected:
        sf::Vector2f measureContent(sf::Vector2f avail) override;

    private:
        sf::FloatRect textInk() const;                       // the box the glyphs really occupy (local text coordinates)
        sf::Vector2f textExtent() const;
        sf::Vector2f iconExtent() const;
        sf::Vector2f contentSize() const;                    // icon + gap + text, as one group
        void applyIconSize();                                // maps iconSize() to the size rules of the icon
        void layoutContent();                                // positions icon and text inside m_rect
        void rebuildShape();                                 // rounded rectangle + border
        void updateTextOutline();                            // applies the hover outline to the text
        sf::Color currentColor() const;

        static inline const sf::Font* s_defaultFont = nullptr;

        // sf::Text has no default constructor in SFML 3, so it is created only when the text is actually set.
        std::optional<sf::Text> m_text;
        Image* m_icon = nullptr;                            // a child widget (owned by the tree); nullptr = no icon

        sf::Vector2f m_iconSize{ 0.f, 0.f };
        IconPos m_iconPlacement = IconPos::Left;
        float m_gap = 6.f;
        sf::Color m_textColor = sf::Color::White;

        sf::Color m_bg;
        sf::Color m_hoverBg;
        sf::Color m_pressedBg;
        float m_radius = 0.f;
        sf::ConvexShape m_shape;

        float m_borderThickness = 0.f;                       // 0 = no border
        sf::Color m_borderColor = sf::Color::Black;

        bool m_hoverOutline = false;                         // false = option disabled
        float m_hoverOutlineThickness = 1.f;
        sf::Color m_hoverOutlineColor = sf::Color::Black;

        bool m_hover = false;
        bool m_down = false;
        std::function<void()> m_onClick;
        std::function<void()> m_onHover;
    };
}