#include "stdafx.h"
#include "ui/widgets/TextField.h"

namespace ui
{
    namespace {

        constexpr float kCaretWidth = 2.f;
        constexpr float kBlinkPeriod = 0.5f;      // seconds
        constexpr float kMinThumb = 20.f;      // smallest scrollbar thumb height
        constexpr float kScrollbarGap = 4.f;       // space between the text area and the scrollbar
        constexpr float kWheelLines = 3.f;       // lines per wheel notch
        constexpr float kNoWrap = std::numeric_limits<float>::max();

        // Restricts drawing to `area` (in UI coordinates) and returns the previous view,
        // which the caller must restore. Works by shrinking the viewport of the view to the area.
        sf::View clipTo(sf::RenderTarget& t, const sf::FloatRect& area) {
            const sf::View previous = t.getView();
            const sf::Vector2f size(t.getSize());
            const sf::Vector2i p0 = t.mapCoordsToPixel(area.position);
            const sf::Vector2i p1 = t.mapCoordsToPixel(area.position + area.size);

            sf::View clip(area);                                   // shows exactly this rectangle, 1:1
            clip.setViewport(sf::FloatRect({ static_cast<float>(p0.x) / size.x, static_cast<float>(p0.y) / size.y },
                { static_cast<float>(p1.x - p0.x) / size.x,
                  static_cast<float>(p1.y - p0.y) / size.y }));
            t.setView(clip);
            return previous;
        }

        sf::Color darker(sf::Color c) {
            auto f = [](std::uint8_t v) { return static_cast<std::uint8_t>(v * 3 / 4); };
            return sf::Color(f(c.r), f(c.g), f(c.b), c.a);
        }

        // Does the whole string fit the mode? Intermediate states are valid too ("-", "5.", ".").
        bool isValidNumber(const sf::String& s, TextField::InputMode mode) {
            if (mode == TextField::InputMode::Any) return true;

            const std::size_t n = s.getSize();
            std::size_t i = 0;
            if (mode != TextField::InputMode::Digits && n > 0 && s[0] == U'-') i = 1;   // a minus only at the start

            bool dot = false;
            for (; i < n; ++i) {
                const char32_t c = s[i];
                if (c >= U'0' && c <= U'9') continue;
                if (mode == TextField::InputMode::Decimal && c == U'.' && !dot) {       // one decimal point
                    dot = true;
                    continue;
                }
                return false;
            }
            return true;
        }

    } // namespace

    TextField::TextField() {
        m_padding = Insets(6.f, 4.f);
    }

    TextField::~TextField() {
        if (s_focus == this) s_focus = nullptr;                // never leave a dangling focus pointer
    }

    void TextField::setDefaultFont(const sf::Font& font) { s_defaultFont = &font; }

    // A hidden window must not keep blocking the game input.
    bool TextField::anyFocused() {
        return s_focus != nullptr && s_focus->isEffectivelyVisible();
    }

    // ---------------------------------------------------------------------
    // settings
    // ---------------------------------------------------------------------
    TextField& TextField::text(const sf::String& str) {
        m_string = str;
        sanitize();
        if (m_maxLength > 0 && m_string.getSize() > m_maxLength)
            m_string = m_string.substring(0, m_maxLength);

        m_caret = 0;
        m_scrollX = 0.f;
        m_scrollY = 0.f;
        m_linesDirty = true;                                   // size doesn't depend on the text: no invalidate
        refreshDisplay();
        return *this;
    }

    TextField& TextField::multiline(bool on) {
        if (m_multiline == on) return *this;
        m_multiline = on;
        sanitize();                                            // single-line can't contain '\n'
        m_caret = std::min(m_caret, m_string.getSize());
        refreshDisplay();
        m_scrollX = m_scrollY = 0.f;
        m_linesDirty = true;
        invalidate();                                          // the content size changes
        return *this;
    }

    TextField& TextField::readOnly(bool on) { m_readOnly = on; return *this; }

    TextField& TextField::maxLength(std::size_t n) { m_maxLength = n; return *this; }

    TextField& TextField::inputMode(InputMode mode) {
        m_inputMode = mode;
        sanitize();                                            // the current text must fit the new mode
        m_caret = std::min(m_caret, m_string.getSize());
        refreshDisplay();
        m_linesDirty = true;
        return *this;
    }

    TextField& TextField::maskChar(char32_t ch) {
        m_mask = ch;
        refreshDisplay();
        m_linesDirty = true;                                   // the displayed text changes, the size doesn't
        return *this;
    }

    std::optional<double> TextField::getNumber() const {
        const std::string s = m_string.toAnsiString();         // digits, '-' and '.' are plain ASCII
        if (s.empty()) return std::nullopt;
        try {
            std::size_t used = 0;
            const double value = std::stod(s, &used);
            if (used != s.size()) return std::nullopt;
            return value;
        }
        catch (...) {
            return std::nullopt;                               // "-", ".", "-." and so on
        }
    }

    TextField& TextField::font(const sf::Font& f) {
        m_font = &f;
        m_linesDirty = true;
        invalidate();
        return *this;
    }

    TextField& TextField::textSize(unsigned size) {
        m_charSize = size;
        m_linesDirty = true;
        invalidate();
        return *this;
    }

    TextField& TextField::textColor(sf::Color c) {
        m_textColor = c;
        for (auto& t : m_lineTexts) t.setFillColor(c);
        return *this;
    }

    TextField& TextField::background(sf::Color c) { m_bg = c; return *this; }

    TextField& TextField::rows(int n) {
        m_rows = std::max(1, n);
        invalidate();
        return *this;
    }

    TextField& TextField::preferredWidth(float w) {
        m_preferredWidth = std::max(0.f, w);
        invalidate();
        return *this;
    }

    TextField& TextField::scrollbarWidth(float w) {
        m_scrollbarWidth = std::max(4.f, w);
        m_linesDirty = true;                                   // the text area width changes
        invalidate();
        return *this;
    }

    TextField& TextField::scrollbarColors(sf::Color track, sf::Color thumb) {
        m_trackColor = track;
        m_thumbColor = thumb;
        return *this;
    }

    TextField& TextField::border(float thickness, sf::Color color) {
        const float t = std::max(0.f, thickness);
        m_borderColor = color;                                  // color doesn't affect layout
        if (t != m_borderThickness) {
            m_borderThickness = t;
            m_linesDirty = true;                                // the text area changes: re-wrap
            invalidate();                                       // the content size changes
        }
        return *this;
    }

    TextField& TextField::focusBorderColor(sf::Color color) {
        m_focusBorderColor = color;
        return *this;
    }

    TextField& TextField::onChange(std::function<void(const sf::String&)> cb) {
        m_onChange = std::move(cb);
        return *this;
    }

    TextField& TextField::onSubmit(std::function<void()> cb) {
        m_onSubmit = std::move(cb);
        return *this;
    }

    void TextField::focus() {
        s_focus = this;
        resetBlink();
    }

    void TextField::blur() {
        if (s_focus == this) s_focus = nullptr;
        m_dragging = false;
    }

    // '\r' is dropped; '\n' becomes a space in single-line mode;
    // in a numeric mode only the characters that keep the text valid are kept.
    void TextField::sanitize() {
        for (std::size_t i = 0; i < m_string.getSize();) {
            if (m_string[i] == U'\r') m_string.erase(i);
            else ++i;
        }
        if (!m_multiline) {
            for (std::size_t i = 0; i < m_string.getSize(); ++i)
                if (m_string[i] == U'\n') m_string[i] = U' ';
        }

        if (m_inputMode != InputMode::Any) {
            sf::String kept;
            for (std::size_t i = 0; i < m_string.getSize(); ++i) {
                char32_t c = m_string[i];
                if (m_inputMode == InputMode::Decimal && c == U',') c = U'.';
                sf::String candidate = kept;
                candidate += sf::String(c);
                if (isValidNumber(candidate, m_inputMode)) kept = candidate;
            }
            m_string = kept;
        }
    }

    // The masked copy has the same length as the text, so every index works for both.
    // New lines are kept, otherwise the line structure would change.
    void TextField::refreshDisplay() {
        m_display.clear();
        if (m_mask == 0) return;

        for (std::size_t i = 0; i < m_string.getSize(); ++i)
            m_display += sf::String(m_string[i] == U'\n' ? U'\n' : m_mask);
    }

    const sf::String& TextField::shown() const {
        return m_mask != 0 ? m_display : m_string;
    }

    // ---------------------------------------------------------------------
    // font / metrics
    // ---------------------------------------------------------------------
    const sf::Font* TextField::activeFont() const {
        return m_font ? m_font : s_defaultFont;
    }

    float TextField::lineHeight() const {
        const sf::Font* f = activeFont();
        return f ? f->getLineSpacing(m_charSize) : 0.f;
    }

    // Measured with sf::Text itself, so the caret always matches the drawn glyphs.
    float TextField::measureWidth(const sf::String& s) const {
        const sf::Font* f = activeFont();
        if (!f || s.isEmpty()) return 0.f;
        const sf::Text t(*f, s, m_charSize);
        const sf::FloatRect b = t.getLocalBounds();
        return b.position.x + b.size.x;
    }

    float TextField::rangeWidth(std::size_t b, std::size_t e) const {
        return measureWidth(shown().substring(b, e - b));
    }

    // ---------------------------------------------------------------------
    // geometry
    // ---------------------------------------------------------------------
    // Box model: widget rectangle = border + padding + inner area (text and scrollbar).
    sf::FloatRect TextField::innerRect() const {
        const float b = m_borderThickness;
        return sf::FloatRect({ m_rect.position.x + m_padding.l + b, m_rect.position.y + m_padding.t + b },
            { m_rect.size.x - padHorizontal() - 2.f * b, m_rect.size.y - padVertical() - 2.f * b });
    }

    sf::FloatRect TextField::textArea() const {
        sf::FloatRect a = innerRect();
        if (m_multiline) a.size.x = std::max(0.f, a.size.x - m_scrollbarWidth - kScrollbarGap);
        return a;
    }

    sf::FloatRect TextField::trackRect() const {
        const sf::FloatRect in = innerRect();
        return sf::FloatRect({ in.position.x + in.size.x - m_scrollbarWidth, in.position.y },
            { m_scrollbarWidth, in.size.y });
    }

    float TextField::contentHeight() const {
        return static_cast<float>(m_lines.size()) * lineHeight();
    }

    float TextField::maxScrollY() const {
        return std::max(0.f, contentHeight() - textArea().size.y);
    }

    sf::FloatRect TextField::thumbRect() const {
        const sf::FloatRect track = trackRect();
        const float contentH = contentHeight();
        const float areaH = textArea().size.y;
        if (contentH <= areaH || contentH <= 0.f) return track;        // everything is visible: full thumb

        const float h = std::clamp(track.size.y * areaH / contentH,
            std::min(kMinThumb, track.size.y), track.size.y);
        const float maxS = maxScrollY();
        const float t = maxS > 0.f ? m_scrollY / maxS : 0.f;
        return sf::FloatRect({ track.position.x, track.position.y + (track.size.y - h) * t },
            { track.size.x, h });
    }

    // ---------------------------------------------------------------------
    // layout of lines
    // ---------------------------------------------------------------------
    void TextField::ensureLayout() {
        if (!m_linesDirty) return;
        if (!activeFont()) return;                              // nothing can be measured without a font
        if (m_multiline && textArea().size.x <= 0.f) return;    // arrange() has not run yet

        rebuildLines();
        m_linesDirty = false;
        m_caret = std::min(m_caret, m_string.getSize());
        updateCaretCache();
        clampScroll();
    }

    void TextField::rebuildLines() {
        m_lines.clear();
        m_lineTexts.clear();

        const float maxW = m_multiline ? textArea().size.x : kNoWrap;
        const std::size_t n = m_string.getSize();

        std::size_t b = 0;
        while (true) {
            std::size_t e = b;
            while (e < n && m_string[e] != U'\n') ++e;          // logical line = up to '\n'
            wrapLogicalLine(b, e, maxW);
            if (e >= n) break;
            b = e + 1;                                          // skip the '\n'
        }
    }

    // Splits one logical line [b, e) into visual lines no wider than maxW: by words,
    // and inside a word if the word alone is wider than the line.
    void TextField::wrapLogicalLine(std::size_t b, std::size_t e, float maxW) {
        if (b == e || maxW >= kNoWrap || rangeWidth(b, e) <= maxW) {
            addLine(b, e, true);
            return;
        }

        std::size_t start = b;
        while (start < e) {
            if (rangeWidth(start, e) <= maxW) {                 // the rest fits on one line
                addLine(start, e, true);
                return;
            }

            // greedy: take whole words (with the spaces after them) while they fit
            std::size_t pos = start;
            std::size_t split = start;
            while (pos < e) {
                std::size_t wordEnd = pos;
                while (wordEnd < e && shown()[wordEnd] != U' ') ++wordEnd;
                std::size_t spacesEnd = wordEnd;
                while (spacesEnd < e && shown()[spacesEnd] == U' ') ++spacesEnd;

                if (rangeWidth(start, wordEnd) > maxW) break;   // trailing spaces may hang over the edge
                split = spacesEnd;
                pos = spacesEnd;
            }

            if (split == start) {                               // one word is wider than the line: cut inside it
                split = start + 1;
                while (split < e && rangeWidth(start, split + 1) <= maxW) ++split;
            }

            addLine(start, split, split == e);
            start = split;
        }
    }

    void TextField::addLine(std::size_t b, std::size_t e, bool hardEnd) {
        m_lines.push_back({ b, e, hardEnd });
        m_lineTexts.emplace_back(*activeFont(), shown().substring(b, e - b), m_charSize);
        m_lineTexts.back().setFillColor(m_textColor);
    }

    void TextField::arrange(sf::FloatRect r) {
        Widget::arrange(r);
        m_linesDirty = true;                                    // the width may have changed: re-wrap
    }

    sf::Vector2f TextField::measureContent(sf::Vector2f /*availInner*/) {
        const float lh = lineHeight();
        const float w = m_preferredWidth + (m_multiline ? m_scrollbarWidth + kScrollbarGap : 0.f);
        const float h = lh * (m_multiline ? static_cast<float>(m_rows) : 1.f);
        return { w + 2.f * m_borderThickness, h + 2.f * m_borderThickness };   // the border is part of the box
    }

    // ---------------------------------------------------------------------
    // caret and scrolling
    // ---------------------------------------------------------------------
    // Which visual line the caret index belongs to. An index equal to the end of a wrapped line
    // is the beginning of the next one; the end of a hard line (before '\n' / end of text) stays on it.
    std::size_t TextField::lineOf(std::size_t index) const {
        for (std::size_t i = 0; i < m_lines.size(); ++i) {
            const Line& l = m_lines[i];
            if (index < l.end || (index == l.end && l.hardEnd)) return i;
        }
        return m_lines.empty() ? 0 : m_lines.size() - 1;
    }

    // A wrapped line ends with spaces that "hang": the caret may not stand after them,
    // otherwise it would visually jump to the next line.
    std::size_t TextField::endLimit(std::size_t line) const {
        const Line& l = m_lines[line];
        if (l.hardEnd) return l.end;
        return l.end > l.begin ? l.end - 1 : l.end;
    }

    // Caret index in a line for a given x offset (the nearest gap between two characters).
    std::size_t TextField::indexInLine(std::size_t line, float x) const {
        const Line& l = m_lines[line];
        const std::size_t limit = endLimit(line);

        float prev = 0.f;
        for (std::size_t k = l.begin; k < limit; ++k) {
            const float next = measureWidth(shown().substring(l.begin, k + 1 - l.begin));
            if (x < (prev + next) * 0.5f) return k;
            prev = next;
        }
        return limit;
    }

    std::size_t TextField::indexAt(sf::Vector2f p) const {
        const float lh = lineHeight();
        if (m_lines.empty() || lh <= 0.f) return 0;

        const sf::FloatRect ta = textArea();
        std::size_t line = 0;
        if (m_multiline) {
            const float y = p.y - ta.position.y + m_scrollY;
            const int i = static_cast<int>(std::floor(y / lh));
            line = static_cast<std::size_t>(std::clamp(i, 0, static_cast<int>(m_lines.size()) - 1));
        }
        const float x = p.x - ta.position.x + (m_multiline ? 0.f : m_scrollX);
        return indexInLine(line, x);
    }

    void TextField::updateCaretCache() {
        if (m_lines.empty()) {
            m_caretLine = 0;
            m_caretX = 0.f;
            return;
        }
        m_caretLine = lineOf(m_caret);
        const Line& l = m_lines[m_caretLine];
        m_caretX = measureWidth(shown().substring(l.begin, m_caret - l.begin));
    }

    void TextField::clampScroll() {
        if (m_multiline) {
            m_scrollY = std::clamp(m_scrollY, 0.f, maxScrollY());
            m_scrollX = 0.f;
        }
        else {
            const float textW = m_lines.empty() ? 0.f : rangeWidth(m_lines[0].begin, m_lines[0].end);
            const float maxX = std::max(0.f, textW + kCaretWidth - textArea().size.x);
            m_scrollX = std::clamp(m_scrollX, 0.f, maxX);
            m_scrollY = 0.f;
        }
    }

    // Scrolls the minimum distance needed to show the caret.
    void TextField::ensureCaretVisible() {
        if (m_lines.empty()) return;
        const sf::FloatRect ta = textArea();

        if (m_multiline) {
            const float lh = lineHeight();
            const float top = static_cast<float>(m_caretLine) * lh;
            if (top < m_scrollY) m_scrollY = top;
            else if (top + lh > m_scrollY + ta.size.y) m_scrollY = top + lh - ta.size.y;
        }
        else {
            if (m_caretX < m_scrollX) m_scrollX = m_caretX;
            else if (m_caretX + kCaretWidth > m_scrollX + ta.size.x) m_scrollX = m_caretX + kCaretWidth - ta.size.x;
        }
        clampScroll();
    }

    void TextField::resetBlink() {
        m_blink = 0.f;
        m_caretOn = true;                                       // the caret is solid right after any action
    }

    // ---------------------------------------------------------------------
    // input
    // ---------------------------------------------------------------------
    void TextField::insertAtCaret(const sf::String& s) {
        if (m_maxLength > 0 && m_string.getSize() + s.getSize() > m_maxLength) return;
        m_string.insert(m_caret, s);
        m_caret += s.getSize();
        afterEdit();
    }

    void TextField::afterEdit() {
        refreshDisplay();                                      // the text changed: rebuild the masked copy
        m_linesDirty = true;
        ensureLayout();
        updateCaretCache();
        ensureCaretVisible();
        resetBlink();
        if (m_onChange) m_onChange(m_string);
    }

    void TextField::onTextEntered(char32_t ch) {
        if (m_readOnly) return;
        if (ch < 32 || ch == 127) return;                       // control characters: Enter/Backspace come as keys

        if (m_inputMode == InputMode::Decimal && ch == U',') ch = U'.';   // both separators are accepted

        if (m_inputMode != InputMode::Any) {
            sf::String candidate = m_string;                    // what the text would look like after the key
            candidate.insert(m_caret, sf::String(ch));
            if (!isValidNumber(candidate, m_inputMode)) return; // the key is ignored
        }
        insertAtCaret(sf::String(ch));
    }

    void TextField::onKeyPressed(sf::Keyboard::Key code) {
        using Key = sf::Keyboard::Key;
        ensureLayout();
        const std::size_t n = m_string.getSize();

        auto moved = [this] {
            updateCaretCache();
            ensureCaretVisible();
            resetBlink();
            };

        switch (code) {
        case Key::Left:
            if (m_caret > 0) --m_caret;
            moved();
            break;

        case Key::Right:
            if (m_caret < n) ++m_caret;
            moved();
            break;

        case Key::Home:
            if (!m_lines.empty()) m_caret = m_lines[m_caretLine].begin;
            moved();
            break;

        case Key::End:
            if (!m_lines.empty()) m_caret = endLimit(m_caretLine);
            moved();
            break;

        case Key::Up:
        case Key::Down:
            if (!m_multiline || m_lines.empty()) break;
            if (code == Key::Up)
                m_caret = (m_caretLine == 0) ? 0 : indexInLine(m_caretLine - 1, m_caretX);
            else
                m_caret = (m_caretLine + 1 >= m_lines.size()) ? n : indexInLine(m_caretLine + 1, m_caretX);
            moved();
            break;

        case Key::Backspace:
            if (!m_readOnly && m_caret > 0) {
                m_string.erase(m_caret - 1);
                --m_caret;
                afterEdit();
            }
            break;

        case Key::Delete:
            if (!m_readOnly && m_caret < n) {
                m_string.erase(m_caret);
                afterEdit();
            }
            break;

        case Key::Enter:
            if (m_multiline) {
                if (!m_readOnly) insertAtCaret(sf::String(U'\n'));
            }
            else if (m_onSubmit) {
                m_onSubmit();
            }
            break;

        case Key::Escape:
            blur();
            break;

        default:
            break;
        }
    }

    bool TextField::handleEvent(const sf::Event& e) {
        if (!m_visible) return false;
        ensureLayout();

        // ----- mouse press: focus, caret placement, scrollbar -----
        if (const auto* pr = e.getIf<sf::Event::MouseButtonPressed>()) {
            if (pr->button != sf::Mouse::Button::Left) return false;
            const sf::Vector2f p(pr->position);

            if (!m_rect.contains(p)) {
                blur();                                         // a click elsewhere takes the focus away
                return false;
            }
            focus();

            if (m_multiline && trackRect().contains(p)) {
                const sf::FloatRect thumb = thumbRect();
                if (thumb.contains(p)) {                        // start dragging the thumb
                    m_dragging = true;
                    m_dragGrab = p.y - thumb.position.y;
                }
                else {                                        // click on the track: scroll by a page
                    const float page = textArea().size.y;
                    m_scrollY += (p.y < thumb.position.y ? -page : page);
                    clampScroll();
                }
                return true;
            }

            m_caret = indexAt(p);
            updateCaretCache();
            ensureCaretVisible();
            resetBlink();
            return true;
        }

        // ----- thumb dragging -----
        if (const auto* mv = e.getIf<sf::Event::MouseMoved>()) {
            if (!m_dragging) return false;

            const sf::Vector2f p(mv->position);
            const sf::FloatRect track = trackRect();
            const sf::FloatRect thumb = thumbRect();
            const float travel = track.size.y - thumb.size.y;
            if (travel > 0.f) {
                const float t = std::clamp((p.y - m_dragGrab - track.position.y) / travel, 0.f, 1.f);
                m_scrollY = t * maxScrollY();
            }
            return true;
        }

        if (const auto* rl = e.getIf<sf::Event::MouseButtonReleased>()) {
            if (rl->button == sf::Mouse::Button::Left && m_dragging) {
                m_dragging = false;
                return true;
            }
            return false;
        }

        // ----- mouse wheel over the field -----
        if (const auto* wh = e.getIf<sf::Event::MouseWheelScrolled>()) {
            if (m_multiline && wh->wheel == sf::Mouse::Wheel::Vertical &&
                m_rect.contains(sf::Vector2f(wh->position))) {
                m_scrollY -= wh->delta * lineHeight() * kWheelLines;
                clampScroll();
                return true;
            }
            return false;
        }

        // ----- keyboard: only for the focused field, and it consumes everything so that
        // typed letters don't also trigger game hotkeys -----
        if (s_focus != this) return false;

        if (const auto* te = e.getIf<sf::Event::TextEntered>()) {
            onTextEntered(te->unicode);
            return true;
        }
        if (const auto* kp = e.getIf<sf::Event::KeyPressed>()) {
            onKeyPressed(kp->code);
            return true;
        }
        if (e.is<sf::Event::KeyReleased>()) return true;

        return false;
    }

    void TextField::update(float dt) {
        if (!m_visible || s_focus != this) return;

        m_blink += dt;
        if (m_blink >= kBlinkPeriod) {
            m_blink -= kBlinkPeriod;
            m_caretOn = !m_caretOn;                             // only drawing changes: no invalidate
        }
    }

    // ---------------------------------------------------------------------
    // drawing
    // ---------------------------------------------------------------------
    void TextField::draw(sf::RenderTarget& t) {
        if (!m_visible) return;
        ensureLayout();

        // background
        if (m_bg.a > 0) {
            sf::RectangleShape bg(m_rect.size);
            bg.setPosition(m_rect.position);
            bg.setFillColor(m_bg);
            t.draw(bg);
        }

        const sf::FloatRect ta = textArea();
        const float lh = lineHeight();

        // text and caret, clipped to the text area
        if (ta.size.x > 0.f && ta.size.y > 0.f && lh > 0.f) {
            const sf::View previous = clipTo(t, ta);

            const float originX = ta.position.x - (m_multiline ? 0.f : m_scrollX);
            auto lineTop = [&](std::size_t i) {
                return m_multiline ? ta.position.y + static_cast<float>(i) * lh - m_scrollY
                    : ta.position.y + (ta.size.y - lh) / 2.f;      // centered vertically
                };

            for (std::size_t i = 0; i < m_lineTexts.size(); ++i) {
                const float y = lineTop(i);
                if (y + lh < ta.position.y || y > ta.position.y + ta.size.y) continue;   // not visible
                m_lineTexts[i].setPosition({ std::round(originX), std::round(y) });
                t.draw(m_lineTexts[i]);
            }

            if (s_focus == this && m_caretOn) {
                sf::RectangleShape caret({ kCaretWidth, lh });
                caret.setPosition({ std::round(originX + m_caretX), std::round(lineTop(m_caretLine)) });
                caret.setFillColor(m_textColor);
                t.draw(caret);
            }

            t.setView(previous);
        }

        // scrollbar: beside the text area, so it never covers the text
        if (m_multiline) {
            const sf::FloatRect track = trackRect();
            sf::RectangleShape trackShape(track.size);
            trackShape.setPosition(track.position);
            trackShape.setFillColor(m_trackColor);
            t.draw(trackShape);

            const sf::FloatRect thumb = thumbRect();
            sf::RectangleShape thumbShape(thumb.size);
            thumbShape.setPosition(thumb.position);
            thumbShape.setFillColor(m_dragging ? darker(m_thumbColor) : m_thumbColor);
            t.draw(thumbShape);
        }

        // border: drawn last, inside the widget rectangle; changes color while the field has focus
        const float bt = std::min(m_borderThickness, std::min(m_rect.size.x, m_rect.size.y) / 2.f);
        if (bt > 0.f) {
            sf::RectangleShape frame(m_rect.size);
            frame.setPosition(m_rect.position);
            frame.setFillColor(sf::Color::Transparent);
            frame.setOutlineThickness(-bt);                     // negative = drawn inside the rectangle
            frame.setOutlineColor(s_focus == this ? m_focusBorderColor : m_borderColor);
            t.draw(frame);
        }
    }
}