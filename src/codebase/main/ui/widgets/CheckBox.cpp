#include "stdafx.h"
#include "ui/widgets/CheckBox.h"

namespace ui
{
    CheckBox::CheckBox() = default;

    void CheckBox::setDefaultFont(const sf::Font& font) {
        s_defaultFont = &font;
    }

    // ---------------------------------------------------------------------
    // state
    // ---------------------------------------------------------------------
    CheckBox& CheckBox::checked(bool value) {
        m_checked = value;                                      // no layout change, no callback
        return *this;
    }

    CheckBox& CheckBox::readOnly(bool on) {
        m_readOnly = on;
        return *this;
    }

    // ---------------------------------------------------------------------
    // label
    // ---------------------------------------------------------------------
    CheckBox& CheckBox::text(const sf::String& str, unsigned size, const sf::Font* font) {
        if (str.isEmpty()) {                                    // no text = no label
            m_text.reset();
            invalidate();
            return *this;
        }

        const sf::Font* f = font ? font : s_defaultFont;
        if (!f) {
            std::cerr << "CheckBox::text: no font passed and no default font set\n";
            return *this;
        }

        if (m_text) {
            m_text->setFont(*f);
            m_text->setString(str);
            m_text->setCharacterSize(size);
        }
        else {
            m_text.emplace(*f, str, size);
        }
        m_text->setFillColor(m_textColor);

        invalidate();                                           // the label size changes the widget size
        return *this;
    }

    CheckBox& CheckBox::textColor(sf::Color c) {
        m_textColor = c;
        if (m_text) m_text->setFillColor(c);
        return *this;
    }

    CheckBox& CheckBox::labelSide(LabelSide side) {
        if (m_labelSide != side) { m_labelSide = side; invalidate(); }
        return *this;
    }

    CheckBox& CheckBox::gap(float g) {
        if (m_gap != g) { m_gap = g; invalidate(); }
        return *this;
    }

    // ---------------------------------------------------------------------
    // square
    // ---------------------------------------------------------------------
    CheckBox& CheckBox::boxSize(float size) {
        m_boxSize = std::max(4.f, size);
        invalidate();
        return *this;
    }

    // Colors and the border don't affect the layout (the border is drawn inside the square).
    CheckBox& CheckBox::background(sf::Color c) { m_bg = c;         return *this; }
    CheckBox& CheckBox::checkedColor(sf::Color c) { m_checkedBg = c;  return *this; }
    CheckBox& CheckBox::checkColor(sf::Color c) { m_checkColor = c; return *this; }

    CheckBox& CheckBox::border(float thickness, sf::Color color) {
        m_borderThickness = std::max(0.f, thickness);
        m_borderColor = color;
        return *this;
    }

    CheckBox& CheckBox::onChange(std::function<void(bool)> cb) {
        m_onChange = std::move(cb);
        return *this;
    }

    CheckBox& CheckBox::bind(std::function<bool()> source, float interval) {
        m_binding.set(std::move(source), interval);
        return *this;
    }

    CheckBox& CheckBox::unbind() {
        m_binding.clear();
        return *this;
    }

    void CheckBox::update(float dt) {
        if (!m_visible) return;

        bool state = false;
        if (m_binding.poll(dt, state)) m_checked = state;       // no callback: this is the game's own value
    }

    // ---------------------------------------------------------------------
    // events: press inside + release inside = toggle (like a button click)
    // ---------------------------------------------------------------------
    bool CheckBox::handleEvent(const sf::Event& e) {
        if (!m_visible) return false;

        if (const auto* pr = e.getIf<sf::Event::MouseButtonPressed>()) {
            if (pr->button == sf::Mouse::Button::Left && m_rect.contains(sf::Vector2f(pr->position))) {
                m_down = true;
                return true;                                    // consumed, also in read-only mode
            }
            return false;
        }

        if (const auto* rl = e.getIf<sf::Event::MouseButtonReleased>()) {
            if (rl->button == sf::Mouse::Button::Left && m_down) {
                m_down = false;
                if (!m_readOnly && m_rect.contains(sf::Vector2f(rl->position))) {
                    m_checked = !m_checked;
                    if (m_onChange) m_onChange(m_checked);      // the callback gets the new state
                }
                return true;
            }
        }
        return false;
    }

    // ---------------------------------------------------------------------
    // layout
    // ---------------------------------------------------------------------
    sf::Vector2f CheckBox::textExtent() const {
        if (!m_text) return { 0.f, 0.f };
        const auto b = m_text->getLocalBounds();
        const float h = m_text->getFont().getLineSpacing(m_text->getCharacterSize());   // same height for any text
        return { b.position.x + b.size.x, h };
    }

    // measure: square + gap + label; the height is the taller of the two
    sf::Vector2f CheckBox::measureContent(sf::Vector2f /*availInner*/) {
        const sf::Vector2f ts = textExtent();
        const float w = m_boxSize + (m_text ? m_gap + ts.x : 0.f);
        const float h = std::max(m_boxSize, ts.y);
        return { w, h };
    }

    void CheckBox::arrange(sf::FloatRect r) {
        Widget::arrange(r);                                     // stores m_rect
        layoutContent();
    }

    // The group (square + label) is placed at the left side of the inner area,
    // and both parts are centered vertically.
    void CheckBox::layoutContent() {
        const sf::Vector2f innerPos{ m_rect.position.x + m_padding.l, m_rect.position.y + m_padding.t };
        const float innerH = m_rect.size.y - padVertical();

        const sf::Vector2f ts = textExtent();
        const float rowH = std::max(m_boxSize, ts.y);
        const float top = innerPos.y + (innerH - rowH) / 2.f;
        const float boxY = top + (rowH - m_boxSize) / 2.f;
        const float textY = top + (rowH - ts.y) / 2.f;

        if (!m_text) {
            m_boxPos = { innerPos.x, boxY };
            return;
        }

        if (m_labelSide == LabelSide::Right) {
            m_boxPos = { innerPos.x, boxY };
            m_text->setPosition({ innerPos.x + m_boxSize + m_gap, textY });
        }
        else {
            m_text->setPosition({ innerPos.x, textY });
            m_boxPos = { innerPos.x + ts.x + m_gap, boxY };
        }
    }

    // ---------------------------------------------------------------------
    // drawing
    // ---------------------------------------------------------------------
    void CheckBox::draw(sf::RenderTarget& t) {
        if (!m_visible) return;

        // the square: fill depends on the state; the border is drawn inside, so the size stays m_boxSize
        sf::RectangleShape box({ m_boxSize, m_boxSize });
        box.setPosition(m_boxPos);
        box.setFillColor(m_checked ? m_checkedBg : m_bg);

        const float bt = std::min(m_borderThickness, m_boxSize / 2.f);
        if (bt > 0.f) {
            box.setOutlineThickness(-bt);                       // negative = inside
            box.setOutlineColor(m_borderColor);
        }
        t.draw(box);

        if (m_checked) drawCheckMark(t);
        if (m_text) t.draw(*m_text);
    }

    // A simple check mark: two thick segments forming a "V", sized relative to the square.
    void CheckBox::drawCheckMark(sf::RenderTarget& t) const {
        const float s = m_boxSize;
        const sf::Vector2f p1 = m_boxPos + sf::Vector2f(0.22f * s, 0.52f * s);   // left end
        const sf::Vector2f p2 = m_boxPos + sf::Vector2f(0.43f * s, 0.73f * s);   // bottom corner
        const sf::Vector2f p3 = m_boxPos + sf::Vector2f(0.80f * s, 0.29f * s);   // right end
        const float th = std::max(1.5f, s * 0.13f);                              // thickness

        auto segment = [&](sf::Vector2f a, sf::Vector2f b) {
            const sf::Vector2f d = b - a;
            const float len = std::sqrt(d.x * d.x + d.y * d.y);

            sf::RectangleShape line({ len, th });
            line.setOrigin({ 0.f, th / 2.f });                  // rotate around the start, centered on the line
            line.setPosition(a);
            line.setRotation(sf::radians(std::atan2(d.y, d.x)));
            line.setFillColor(m_checkColor);
            t.draw(line);
            };

        segment(p1, p2);
        segment(p2, p3);

        sf::CircleShape joint(th / 2.f);                        // rounds the corner where the segments meet
        joint.setOrigin({ th / 2.f, th / 2.f });
        joint.setPosition(p2);
        joint.setFillColor(m_checkColor);
        t.draw(joint);
    }
}