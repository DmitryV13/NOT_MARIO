#pragma once

using namespace sf;

#include "ui/widgets/WidgetT.h"
#include "ui/widgets/Binding.h"

// Checkbox: a square with a border, a simple check mark when checked, and an optional text label.
//
//   [ ] Label      (LabelSide::Right, default)
//   Label [ ]      (LabelSide::Left)
//
// A click anywhere on the widget (the square or the label) toggles it.
// In read-only mode the state is shown but the user can't change it.
//
// The font is NOT owned: it must outlive the widget.
namespace ui
{
    class CheckBox : public WidgetT<CheckBox> {
    public:
        enum class LabelSide { Right, Left };                    // where the label is relative to the square

        CheckBox();

        const char* kind() const override { return "CheckBox"; }

        // ---------- resources ----------
        static void setDefaultFont(const sf::Font& font);        // used when text() gets no font

        // ---------- state ----------
        // Programmatic change: onChange is NOT called (only user clicks call it).
        CheckBox& checked(bool value);
        bool isChecked() const { return m_checked; }
        CheckBox& readOnly(bool on);                            // default: false
        bool getValue() const { return m_checked; }

        // ---------- label (optional) ----------
        // An empty string removes the label. font == nullptr -> the default font is used.
        CheckBox& text(const sf::String& str, unsigned size = 20, const sf::Font* font = nullptr);
        CheckBox& textColor(sf::Color c);                       // default: white
        CheckBox& labelSide(LabelSide side);                    // default: Right
        CheckBox& gap(float g);                                 // space between the square and the label

        // ---------- square ----------
        CheckBox& boxSize(float size);                          // side of the square, default: 20
        CheckBox& background(sf::Color c);                      // unchecked fill, default: white
        CheckBox& checkedColor(sf::Color c);                    // checked fill, default: blue
        CheckBox& checkColor(sf::Color c);                      // check mark, default: white
        CheckBox& border(float thickness, sf::Color color = sf::Color(70, 70, 70));   // 0 = no border

        // ---------- callback ----------
        // The new state is known only when the user clicks, so it is passed as a parameter.
        CheckBox& onChange(std::function<void(bool)> cb);

        // ---------- binding to the game state ----------
        // The checkbox polls `source` every frame (or at most once per `interval` seconds) and takes the
        // returned state when it CHANGES. onChange is NOT called for it. After a user click the checkbox
        // is synchronized with the source again, so a rejected change doesn't stay on the screen.
        //     box.bind([&]{ return settings.sound; }).onChange([&](bool on){ settings.sound = on; });
        CheckBox& bind(std::function<bool()> source, float interval = 0.f);
        CheckBox& unbind();

        bool handleEvent(const sf::Event& e) override;
        void draw(sf::RenderTarget& t) override;
        void update(float dt) override;                          // polls the binding
        void arrange(sf::FloatRect r) override;

    protected:
        sf::Vector2f measureContent(sf::Vector2f availInner) override;

    private:
        sf::Vector2f textExtent() const;
        void layoutContent();                                    // positions the square and the label
        void drawCheckMark(sf::RenderTarget& t) const;

        static inline const sf::Font* s_defaultFont = nullptr;

        std::optional<sf::Text> m_text;                          // sf::Text has no default constructor in SFML 3

        bool m_checked = false;
        bool m_readOnly = false;
        bool m_down = false;                                     // pressed inside, waiting for the release

        LabelSide m_labelSide = LabelSide::Right;
        float m_gap = 8.f;
        float m_boxSize = 20.f;
        sf::Vector2f m_boxPos;                                   // top-left corner of the square (set in arrange)

        sf::Color m_textColor = sf::Color::White;
        sf::Color m_bg = sf::Color::White;
        sf::Color m_checkedBg{ 40, 110, 220 };                   // blue
        sf::Color m_checkColor = sf::Color::White;
        float m_borderThickness = 2.f;
        sf::Color m_borderColor{ 70, 70, 70 };

        std::function<void(bool)> m_onChange;
        Binding<bool> m_binding;
    };
}