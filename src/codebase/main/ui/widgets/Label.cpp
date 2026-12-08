#include "stdafx.h"
#include "ui/widgets/Label.h"

namespace ui
{
    namespace {

        constexpr float kScrollbarGap = 4.f;       // space between the text area and the scrollbar
        constexpr float kWheelLines = 3.f;       // lines per wheel notch

    } // namespace

    Label::Label() = default;

    void Label::setDefaultFont(const sf::Font& font) { s_defaultFont = &font; }

    // ---------------------------------------------------------------------
    // content
    // ---------------------------------------------------------------------
    Label& Label::text(const sf::String& str) {
        m_string = str;
        sanitize();
        m_linesDirty = true;
        m_scroll.setOffset(0.f);
        if (!m_multiline) invalidate();                         // single-line: the size follows the text
        return *this;
    }

    // resetScroll: a new text starts at the top; a bound text keeps the scroll position.
    void Label::applyText(const sf::String& str, bool resetScroll) {
        m_string = str;
        sanitize();
        m_linesDirty = true;
        if (resetScroll) m_scroll.setOffset(0.f);
        if (!m_multiline) invalidate();                         // single-line: the size follows the text
    }

    Label& Label::bind(std::function<sf::String()> source, float interval) {
        m_binding.set(std::move(source), interval);
        return *this;
    }

    Label& Label::unbind() {
        m_binding.clear();
        return *this;
    }

    Label& Label::multiline(bool on) {
        if (m_multiline == on) return *this;
        m_multiline = on;
        sanitize();                                             // single-line can't contain '\n'
        m_scroll.setOffset(0.f);
        m_linesDirty = true;
        invalidate();                                           // the content size changes
        return *this;
    }

    // '\r' is dropped; '\n' becomes a space in single-line mode.
    void Label::sanitize() {
        for (std::size_t i = 0; i < m_string.getSize();) {
            if (m_string[i] == U'\r') m_string.erase(i);
            else ++i;
        }
        if (!m_multiline) {
            for (std::size_t i = 0; i < m_string.getSize(); ++i)
                if (m_string[i] == U'\n') m_string[i] = U' ';
        }
    }

    // ---------------------------------------------------------------------
    // look
    // ---------------------------------------------------------------------
    Label& Label::font(const sf::Font& f) {
        m_font = &f;
        m_linesDirty = true;
        invalidate();
        return *this;
    }

    Label& Label::textSize(unsigned size) {
        m_charSize = size;
        m_linesDirty = true;
        invalidate();
        return *this;
    }

    Label& Label::textColor(sf::Color c) {
        m_textColor = c;
        for (auto& t : m_lineTexts) t.setFillColor(c);
        return *this;
    }

    Label& Label::background(sf::Color c) { m_bg = c; return *this; }

    Label& Label::textAlign(TextAlign a) {
        m_align = a;
        m_linesDirty = true;                                    // line offsets change, the size doesn't
        return *this;
    }

    Label& Label::rows(int n) {
        m_rows = std::max(1, n);
        invalidate();
        return *this;
    }

    Label& Label::preferredWidth(float w) {
        m_preferredWidth = std::max(0.f, w);
        invalidate();
        return *this;
    }

    // ---------------------------------------------------------------------
    // scrolling
    // ---------------------------------------------------------------------
    Label& Label::scrollbar(bool show) {
        m_showScrollbar = show;
        m_linesDirty = true;                                    // the text area width changes
        invalidate();
        return *this;
    }

    Label& Label::scrollbarWidth(float w) {
        m_scrollbarWidth = std::max(4.f, w);
        m_linesDirty = true;
        invalidate();
        return *this;
    }

    Label& Label::scrollbarColors(sf::Color track, sf::Color thumb) {
        m_scroll.setColors(track, thumb);
        return *this;
    }

    // The layout may not be built yet, so the scroll is applied when the lines are rebuilt.
    Label& Label::scrollToBottom() {
        m_scrollToBottom = true;
        m_linesDirty = true;
        return *this;
    }

    // ---------------------------------------------------------------------
    // font / geometry
    // ---------------------------------------------------------------------
    const sf::Font* Label::activeFont() const {
        return m_font ? m_font : s_defaultFont;
    }

    float Label::lineHeight() const {
        const sf::Font* f = activeFont();
        return f ? f->getLineSpacing(m_charSize) : 0.f;
    }

    sf::FloatRect Label::innerRect() const {
        return sf::FloatRect({ m_rect.position.x + m_padding.l, m_rect.position.y + m_padding.t },
            { m_rect.size.x - padHorizontal(), m_rect.size.y - padVertical() });
    }

    sf::FloatRect Label::textArea() const {
        sf::FloatRect a = innerRect();
        if (m_multiline && m_showScrollbar)
            a.size.x = std::max(0.f, a.size.x - m_scrollbarWidth - kScrollbarGap);
        return a;
    }

    sf::FloatRect Label::trackRect() const {
        const sf::FloatRect in = innerRect();
        return sf::FloatRect({ in.position.x + in.size.x - m_scrollbarWidth, in.position.y },
            { m_scrollbarWidth, in.size.y });
    }

    // ---------------------------------------------------------------------
    // PASS 1: measure
    //   single-line: the size of the text
    //   multi-line:  preferredWidth x rows (the text scrolls, so its length doesn't matter)
    // ---------------------------------------------------------------------
    sf::Vector2f Label::measureContent(sf::Vector2f /*availInner*/) {
        const float lh = lineHeight();

        if (m_multiline) {
            const float w = m_preferredWidth + (m_showScrollbar ? m_scrollbarWidth + kScrollbarGap : 0.f);
            return { w, lh * static_cast<float>(m_rows) };
        }

        const sf::Font* f = activeFont();
        const float w = f ? measureTextWidth(*f, m_charSize, m_string) : 0.f;
        return { w, lh };
    }

    // ---------------------------------------------------------------------
    // PASS 2: arrange (the lines are rebuilt lazily, because they depend on the final width)
    // ---------------------------------------------------------------------
    void Label::arrange(sf::FloatRect r) {
        Widget::arrange(r);
        m_linesDirty = true;
    }

    void Label::ensureLayout() {
        if (!m_linesDirty) return;
        if (!activeFont()) return;                              // nothing can be measured without a font
        if (m_multiline && textArea().size.x <= 0.f) return;    // arrange() has not run yet

        rebuildLines();
        m_linesDirty = false;
    }

    void Label::rebuildLines() {
        const sf::Font& f = *activeFont();
        const sf::FloatRect ta = textArea();

        m_lines = wrapText(m_string, f, m_charSize, m_multiline ? ta.size.x : 0.f);
        m_lineTexts.clear();
        m_lineX.clear();

        for (const TextLine& l : m_lines) {
            m_lineTexts.emplace_back(f, m_string.substring(l.begin, l.end - l.begin), m_charSize);
            m_lineTexts.back().setFillColor(m_textColor);

            // Alignment uses the width WITHOUT the spaces that hang at the end of a wrapped line.
            std::size_t end = l.end;
            while (end > l.begin && m_string[end - 1] == U' ') --end;
            const float w = measureTextWidth(f, m_charSize, m_string.substring(l.begin, end - l.begin));

            float x = 0.f;
            if (m_align == TextAlign::Center) x = (ta.size.x - w) / 2.f;
            else if (m_align == TextAlign::Right) x = ta.size.x - w;
            m_lineX.push_back(std::max(0.f, x));                // a line wider than the area stays left-aligned
        }

        if (m_multiline) {
            m_scroll.setTrack(trackRect());
            m_scroll.setMetrics(ta.size.y, static_cast<float>(m_lines.size()) * lineHeight());
            if (m_scrollToBottom) {
                m_scroll.setOffset(m_scroll.maxOffset());
                m_scrollToBottom = false;
            }
        }
    }

    // ---------------------------------------------------------------------
    // events: only the scrollbar and the wheel; clicks on the text pass through
    // ---------------------------------------------------------------------
    bool Label::handleEvent(const sf::Event& e) {
        if (!m_visible || !m_multiline) return false;
        ensureLayout();

        if (m_showScrollbar && m_scroll.handleMouse(e)) return true;
        return m_scroll.handleWheel(e, m_rect, lineHeight() * kWheelLines);
    }

    // Called every frame by the parent: asks the source, applies the value only when it changed.
    void Label::update(float dt) {
        if (!m_visible) return;

        sf::String value;
        if (m_binding.poll(dt, value)) applyText(value, false);
    }

    // ---------------------------------------------------------------------
    // drawing
    // ---------------------------------------------------------------------
    void Label::draw(sf::RenderTarget& t) {
        if (!m_visible) return;
        ensureLayout();

        if (m_bg.a > 0) {
            sf::RectangleShape bg(m_rect.size);
            bg.setPosition(m_rect.position);
            bg.setFillColor(m_bg);
            t.draw(bg);
        }

        const sf::FloatRect ta = textArea();
        const float lh = lineHeight();

        if (ta.size.x > 0.f && ta.size.y > 0.f && lh > 0.f) {
            ClipScope clip(t, ta);                              // text is cut at the edges of the text area

            const float scroll = m_multiline ? m_scroll.offset() : 0.f;
            for (std::size_t i = 0; i < m_lineTexts.size(); ++i) {
                const float y = m_multiline ? ta.position.y + static_cast<float>(i) * lh - scroll
                    : ta.position.y + (ta.size.y - lh) / 2.f;   // centered vertically
                if (y + lh < ta.position.y || y > ta.position.y + ta.size.y) continue;  // not visible

                m_lineTexts[i].setPosition({ std::round(ta.position.x + m_lineX[i]), std::round(y) });
                t.draw(m_lineTexts[i]);
            }
        }                                                       // the clip view is restored here

        if (m_multiline && m_showScrollbar) m_scroll.draw(t);   // beside the text, outside the clip
    }
}