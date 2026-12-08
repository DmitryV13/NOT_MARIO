#pragma once

using namespace sf;

#include "ui/widgets/WidgetT.h"

// Text field: single-line or multi-line (word wrap + vertical scrolling + scrollbar).
//
// Multi-line layout:   [ text area ........ ] [gap] [ scrollbar ]
// The scrollbar sits BESIDE the text area (never over the text), on the right side.
//
// Editing: click to focus and place the caret, typing, Backspace/Delete, arrows, Home/End,
// Enter (new line in multi-line, onSubmit in single-line), mouse wheel, draggable scrollbar thumb.
// Not included: selection, clipboard, IME.
//
// The font is NOT owned: it must outlive the widget.
namespace ui
{
    class TextField : public WidgetT<TextField> {
    public:
        // What the user may type. Applies to typing and to text(); the other modes reject invalid keys.
        enum class InputMode {
            Any,        // everything (default)
            Digits,     // 0-9 only
            Integer,    // optional leading '-', then digits
            Decimal     // optional leading '-', digits, one decimal point ('.' or ',' is accepted, stored as '.')
        };

        TextField();
        ~TextField() override;

        const char* kind() const override { return "TextField"; }

        // ---------- resources / global state ----------
        static void setDefaultFont(const sf::Font& font);        // used when font() was not called
        static bool anyFocused();                                // use it to block game input while typing

        // ---------- content ----------
        // Pass sf::String (e.g. sf::String(U"Привет")) for non-ASCII text.
        // Setting the text moves the caret and the scroll to the beginning.
        TextField& text(const sf::String& str);
        sf::String getValue() const { return m_string; }

        // ---------- mode ----------
        TextField& multiline(bool on);                          // default: false
        TextField& readOnly(bool on);                           // default: false
        TextField& maxLength(std::size_t n);                    // 0 = unlimited
        TextField& inputMode(InputMode mode);                   // default: Any

        // Shows `ch` instead of every typed character (e.g. '*' for passwords). 0 = off (default).
        // Only the display changes: getText() and onChange() still deliver the real text.
        // The font must contain the glyph.
        TextField& maskChar(char32_t ch);

        // The text as a number; empty if the text is not a complete number (empty, "-", ".", ...).
        std::optional<double> getNumber() const;

        // ---------- look ----------
        TextField& font(const sf::Font& f);
        TextField& textSize(unsigned size);                     // default: 20
        TextField& textColor(sf::Color c);                      // default: black
        TextField& background(sf::Color c);                     // default: white (Transparent = none)
        TextField& rows(int n);                                 // multi-line height when size is "by content"
        TextField& preferredWidth(float w);                     // width when size is "by content"
        TextField& scrollbarWidth(float w);
        TextField& scrollbarColors(sf::Color track, sf::Color thumb);

        // Border around the field. It is part of the box: the text area and the scrollbar are inside it,
        // and its thickness is included in the widget size (the field does not grow when you add it).
        // thickness 0 = no border (default).
        TextField& border(float thickness, sf::Color color = sf::Color::Black);
        TextField& focusBorderColor(sf::Color color);           // border color while the field has focus

        // ---------- callbacks ----------
        // The value is known only when the event happens, so the callback receives it as a parameter.
        TextField& onChange(std::function<void(const sf::String&)> cb);   // after every user edit
        TextField& onSubmit(std::function<void()> cb);                    // Enter in single-line mode

        // ---------- focus ----------
        void focus();
        void blur();
        bool isFocused() const { return s_focus == this; }

        bool handleEvent(const sf::Event& e) override;
        void update(float dt) override;                          // caret blinking
        void draw(sf::RenderTarget& t) override;
        void arrange(sf::FloatRect r) override;

    protected:
        sf::Vector2f measureContent(sf::Vector2f availInner) override;

    private:
        // One visual line = a range [begin, end) of m_string.
        struct Line {
            std::size_t begin;
            std::size_t end;
            bool hardEnd;      // true for the last visual line of a logical line (ends with '\n' or end of text)
        };

        // ----- font / metrics -----
        const sf::Font* activeFont() const;
        float lineHeight() const;
        float measureWidth(const sf::String& s) const;           // width of a string as it is drawn
        float rangeWidth(std::size_t b, std::size_t e) const;

        // ----- geometry -----
        sf::FloatRect innerRect() const;                         // widget rectangle minus padding
        sf::FloatRect textArea() const;                          // inner rectangle minus the scrollbar
        sf::FloatRect trackRect() const;                         // scrollbar track (multi-line only)
        sf::FloatRect thumbRect() const;
        float contentHeight() const;
        float maxScrollY() const;

        // ----- layout of lines -----
        void ensureLayout();
        void rebuildLines();
        void wrapLogicalLine(std::size_t b, std::size_t e, float maxW);
        void addLine(std::size_t b, std::size_t e, bool hardEnd);
        void sanitize();                                         // removes '\r'; '\n' in single-line mode; invalid chars of inputMode
        void refreshDisplay();                                   // rebuilds m_display (the masked text)
        const sf::String& shown() const;                         // what is drawn and measured: m_display or m_string

        // ----- caret and scrolling -----
        std::size_t lineOf(std::size_t index) const;
        std::size_t endLimit(std::size_t line) const;            // last caret index that belongs to the line
        std::size_t indexInLine(std::size_t line, float x) const;
        std::size_t indexAt(sf::Vector2f p) const;               // caret index under a point
        void updateCaretCache();
        void ensureCaretVisible();
        void clampScroll();
        void resetBlink();

        // ----- input -----
        void onTextEntered(char32_t ch);
        void onKeyPressed(sf::Keyboard::Key code);
        void insertAtCaret(const sf::String& s);
        void afterEdit();

        static inline TextField* s_focus = nullptr;             // only one field has focus at a time
        static inline const sf::Font* s_defaultFont = nullptr;

        sf::String m_string;
        std::vector<Line> m_lines;
        std::vector<sf::Text> m_lineTexts;                       // parallel to m_lines
        bool m_linesDirty = true;

        const sf::Font* m_font = nullptr;
        unsigned m_charSize = 20;
        sf::Color m_textColor = sf::Color::Black;
        sf::Color m_bg = sf::Color::White;

        bool m_multiline = false;
        bool m_readOnly = false;
        std::size_t m_maxLength = 0;
        InputMode m_inputMode = InputMode::Any;
        char32_t m_mask = 0;                                     // 0 = no mask
        sf::String m_display;                                    // m_string with every character replaced by m_mask
        int m_rows = 4;
        float m_preferredWidth = 200.f;

        float m_scrollbarWidth = 10.f;
        sf::Color m_trackColor{ 225, 225, 225 };
        sf::Color m_thumbColor{ 150, 150, 150 };

        float m_borderThickness = 0.f;                           // 0 = no border
        sf::Color m_borderColor = sf::Color::Black;
        sf::Color m_focusBorderColor{ 50, 120, 220 };
        bool m_dragging = false;
        float m_dragGrab = 0.f;

        std::size_t m_caret = 0;                                 // index in m_string
        std::size_t m_caretLine = 0;                             // cached
        float m_caretX = 0.f;                                    // cached: x offset inside its line
        float m_scrollX = 0.f;                                   // single-line
        float m_scrollY = 0.f;                                   // multi-line
        float m_blink = 0.f;
        bool m_caretOn = true;

        std::function<void(const sf::String&)> m_onChange;
        std::function<void()> m_onSubmit;
    };
}