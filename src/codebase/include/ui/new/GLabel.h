#pragma once

using namespace sf;

#include "ui/new/ClipScope.h"
#include "ui/new/TextLine.h"
#include "ui/new/VScrollBar.h"
#include "ui/new/WidgetT.h"
#include "ui/new/Binding.h"

// Plain text (not editable).
//
//  Single-line (default): one line; the widget size follows the text; clipped at the widget edges.
//  Multi-line:            word wrap to the widget width + vertical scrolling:
//                           [ text area ........ ] [gap] [ scrollbar ]
//                         The scrollbar sits BESIDE the text, never over it. The mouse wheel scrolls too.
//
// The label doesn't take clicks (they pass through); only its scrollbar and the wheel are interactive.
// The font is NOT owned: it must outlive the widget.
class GLabel : public WidgetT<GLabel> {
public:
    enum class TextAlign { Left, Center, Right };            // text inside the widget (each line separately)

    GLabel();

    const char* kind() const override { return "GLabel"; }

    // ---------- resources ----------
    static void setDefaultFont(const sf::Font& font);        // used when font() was not called

    // ---------- content ----------
    // Pass sf::String (e.g. sf::String(U"Привет")) for non-ASCII text.
    // Setting the text scrolls back to the top.
    GLabel& text(const sf::String& str);
    sf::String getText() const { return m_string; }

    // ---------- mode ----------
    GLabel& multiline(bool on);                              // default: false

    // ---------- look ----------
    GLabel& font(const sf::Font& f);
    GLabel& textSize(unsigned size);                         // default: 20
    GLabel& textColor(sf::Color c);                          // default: white
    GLabel& background(sf::Color c);                         // default: Transparent
    GLabel& textAlign(TextAlign a);                          // default: Left
    GLabel& rows(int n);                                     // multi-line height when the size is "by content"
    GLabel& preferredWidth(float w);                         // multi-line width when the size is "by content"

    // ---------- scrolling (multi-line) ----------
    GLabel& scrollbar(bool show);                            // false: no bar and no reserved space (wheel still works)
    GLabel& scrollbarWidth(float w);
    GLabel& scrollbarColors(sf::Color track, sf::Color thumb);
    GLabel& scrollToBottom();                                // e.g. after appending a line to a log

    // ---------- binding to the game state ----------
    // The label polls `source` every frame (or at most once per `interval` seconds) and shows what it returns.
    // The widget is touched only when the returned value CHANGES.
    // While bound, the source overwrites text() on its next poll: call unbind() to return to manual text.
    // The source may return sf::String or std::string. A bound multi-line text keeps its scroll position.
    GLabel& bind(std::function<sf::String()> source, float interval = 0.f);
    GLabel& unbind();

    bool handleEvent(const sf::Event& e) override;
    void update(float dt) override;                          // polls the binding
    void draw(sf::RenderTarget& t) override;
    void arrange(sf::FloatRect r) override;

protected:
    sf::Vector2f measureContent(sf::Vector2f availInner) override;

private:
    const sf::Font* activeFont() const;
    float lineHeight() const;
    sf::FloatRect innerRect() const;                         // widget rectangle minus padding
    sf::FloatRect textArea() const;                          // inner rectangle minus the scrollbar
    sf::FloatRect trackRect() const;
    void sanitize();                                         // removes '\r'; '\n' in single-line mode
    void ensureLayout();
    void rebuildLines();
    void applyText(const sf::String& str, bool resetScroll);

    sf::String m_string;
    std::vector<TextLine> m_lines;
    std::vector<sf::Text> m_lineTexts;                       // parallel to m_lines
    std::vector<float> m_lineX;                              // x offset of each line inside the text area (alignment)
    bool m_linesDirty = true;
    bool m_scrollToBottom = false;

    VScrollBar m_scroll;
    Binding<sf::String> m_binding;

    const sf::Font* m_font = nullptr;
    unsigned m_charSize = 20;
    sf::Color m_textColor = sf::Color::White;
    sf::Color m_bg = sf::Color::Transparent;
    TextAlign m_align = TextAlign::Left;

    bool m_multiline = false;
    int m_rows = 4;
    float m_preferredWidth = 200.f;
    bool m_showScrollbar = true;
    float m_scrollbarWidth = 10.f;

    static inline const sf::Font* s_defaultFont = nullptr;
};