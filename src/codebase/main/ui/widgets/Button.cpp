#include "stdafx.h"
#include "ui/widgets/Button.h"

namespace ui
{
    namespace {

        // Lightens (d > 0) or darkens (d < 0) a color, keeping alpha.
        sf::Color shift(sf::Color c, int d) {
            auto f = [d](std::uint8_t v) {
                return static_cast<std::uint8_t>(std::clamp(static_cast<int>(v) + d, 0, 255));
                };
            return sf::Color(f(c.r), f(c.g), f(c.b), c.a);
        }

    } // namespace

    Button::Button() {
        m_padding = Insets(14.f, 8.f);
        background(sf::Color(70, 76, 84));
    }

    void Button::setDefaultFont(const sf::Font& font) {
        s_defaultFont = &font;
    }

    // ---------------------------------------------------------------------
    // content
    // ---------------------------------------------------------------------
    Button& Button::text(const std::string& str, unsigned size, const sf::Font* font) {
        const sf::Font* f = font ? font : s_defaultFont;
        if (!f) {
            std::cerr << "Button::text: no font passed and no default font set\n";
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
        updateTextOutline();                                // a new/changed text must respect the option

        invalidate();                                       // text size changes the button size
        return *this;
    }

    Button& Button::textColor(sf::Color c) {
        m_textColor = c;
        if (m_text) m_text->setFillColor(c);
        return *this;
    }

    // The icon is a Image CHILD of the button: it has a parent (so its changes reach the root layout),
    // it is animated by the normal update() recursion, and it supports everything Image does.
    // The texture is NOT copied: it must outlive the button.
    Button& Button::img(const sf::Texture& texture) {
        if (m_icon) {
            m_icon->img(texture);
        }
        else {
            m_icon = &add<Image>(texture);
            applyIconSize();
        }
        invalidate();
        return *this;
    }

    Button& Button::iconSize(sf::Vector2f size) {
        m_iconSize = size;
        applyIconSize();
        invalidate();
        return *this;
    }

    Button& Button::iconPosition(IconPos pos) {
        if (m_iconPlacement != pos) { m_iconPlacement = pos; invalidate(); }
        return *this;
    }

    Button& Button::gap(float g) {
        if (m_gap != g) { m_gap = g; invalidate(); }
        return *this;
    }

    // ---------------------------------------------------------------------
    // look (none of this affects layout, so no invalidate)
    // ---------------------------------------------------------------------
    Button& Button::background(sf::Color c) {
        m_bg = c;
        m_hoverBg = shift(c, 25);
        m_pressedBg = shift(c, -30);
        return *this;
    }

    Button& Button::colors(sf::Color normal, sf::Color hover, sf::Color pressed) {
        m_bg = normal;
        m_hoverBg = hover;
        m_pressedBg = pressed;
        return *this;
    }

    Button& Button::borderRadius(float r) {
        m_radius = std::max(0.f, r);
        rebuildShape();
        return *this;
    }

    // The border is drawn inside the rectangle (negative outline thickness in SFML),
    // so enabling it never changes the button size or the layout.
    Button& Button::border(float thickness, sf::Color color) {
        m_borderThickness = std::max(0.f, thickness);
        m_borderColor = color;
        rebuildShape();
        return *this;
    }

    Button& Button::hoverTextOutline(bool enabled, float thickness, sf::Color color) {
        m_hoverOutline = enabled;
        m_hoverOutlineThickness = std::max(0.f, thickness);
        m_hoverOutlineColor = color;
        updateTextOutline();
        return *this;
    }

    // Outline is on only while: option enabled AND mouse is over the button.
    void Button::updateTextOutline() {
        if (!m_text) return;

        if (m_hoverOutline && m_hover) {
            m_text->setOutlineColor(m_hoverOutlineColor);
            m_text->setOutlineThickness(m_hoverOutlineThickness);
        }
        else {
            m_text->setOutlineThickness(0.f);
        }
    }

    Button& Button::onClick(std::function<void()> cb) {
        m_onClick = std::move(cb);
        return *this;
    }

    Button& Button::onHover(std::function<void()> cb) {
        m_onHover = std::move(cb);
        return *this;
    }

    // ---------------------------------------------------------------------
    // events: press inside + release inside = click
    // ---------------------------------------------------------------------
    bool Button::handleEvent(const sf::Event& e) {
        if (!m_visible) return false;

        if (const auto* mv = e.getIf<sf::Event::MouseMoved>()) {
            if (m_down && !sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
                m_down = false;                                 // the release was lost (e.g. the window was hidden while pressed)
            const bool nowHover = m_rect.contains(sf::Vector2f(mv->position));
            if (nowHover != m_hover) {                      // react only when the state changes
                m_hover = nowHover;
                updateTextOutline();
                if (m_hover && m_onHover) m_onHover();
            }
            return false;                                   // mouse movement is not consumed
        }

        if (const auto* pr = e.getIf<sf::Event::MouseButtonPressed>()) {
            if (pr->button == sf::Mouse::Button::Left && m_rect.contains(sf::Vector2f(pr->position))) {
                m_down = true;
                return true;                                // consumed: the game must not see this click
            }
            return false;
        }

        if (const auto* rl = e.getIf<sf::Event::MouseButtonReleased>()) {
            if (rl->button == sf::Mouse::Button::Left && m_down) {
                m_down = false;                             // reset the state BEFORE calling the callback
                if (m_rect.contains(sf::Vector2f(rl->position)) && m_onClick)
                    m_onClick();
                return true;
            }
        }
        return false;
    }

    // ---------------------------------------------------------------------
    // drawing
    // ---------------------------------------------------------------------
    sf::Color Button::currentColor() const {
        if (m_down) return m_pressedBg;
        if (m_hover) return m_hoverBg;
        return m_bg;
    }

    void Button::draw(sf::RenderTarget& t) {
        if (!m_visible) return;

        m_shape.setFillColor(currentColor());
        t.draw(m_shape);                                    // fill + border (if enabled)

        Widget::draw(t);                                    // the children: the icon (a Image)
        if (m_text) t.draw(*m_text);
    }

    // ---------------------------------------------------------------------
    // layout
    // ---------------------------------------------------------------------
    // The "ink box": the rectangle the glyphs really occupy, in the local coordinates of the text.
    // Its position is NOT zero: the left bearing of the first glyph and the empty space above the
    // glyphs (the text origin is the top of the line, not the top of the letters) are inside it.
    // Centering anything by the text origin instead of the ink box makes the text look shifted,
    // and the bigger the font, the bigger the shift.
    sf::FloatRect Button::textInk() const {
        if (!m_text) return {};
        sf::FloatRect b = m_text->getLocalBounds();

        // SFML adds the outline to the text bounds. Remove it, otherwise the text would change its place
        // and the button its size depending on whether the mouse is over it at layout time.
        const float pad = std::ceil(std::abs(m_text->getOutlineThickness()));
        b.position += sf::Vector2f(pad, pad);
        b.size -= sf::Vector2f(2.f * pad, 2.f * pad);
        return b;
    }

    // Size of the text slot used by the layout: the real width of the glyphs, and the line height of the font
    // (so buttons with "TAKE" and "gy" have the same height).
    sf::Vector2f Button::textExtent() const {
        if (!m_text) return { 0.f, 0.f };
        const float h = m_text->getFont().getLineSpacing(m_text->getCharacterSize());
        return { textInk().size.x, h };
    }

    // Size of the icon slot used by the layout: what the Image asked for in its measure pass.
    sf::Vector2f Button::iconExtent() const {
        if (!m_icon) return { 0.f, 0.f };
        return m_icon->desired();
    }

    // iconSize({w, h}): the icon is exactly w x h (the image fits into it, see Image::Fit).
    // iconSize({0, 0}):  the icon has the natural size of the image.
    void Button::applyIconSize() {
        if (!m_icon) return;
        if (m_iconSize.x > 0.f && m_iconSize.y > 0.f)
            m_icon->width(Size::px(m_iconSize.x)).height(Size::px(m_iconSize.y));
        else
            m_icon->width(Size::content()).height(Size::content());
    }

    sf::Vector2f Button::contentSize() const {
        sf::Vector2f is = iconExtent();
        sf::Vector2f ts = textExtent();

        if (m_icon && m_text) {
            const bool horizontal = m_iconPlacement == IconPos::Left || m_iconPlacement == IconPos::Right;
            return horizontal ? sf::Vector2f{ is.x + m_gap + ts.x, std::max(is.y, ts.y) }
            : sf::Vector2f{ std::max(is.x, ts.x), is.y + m_gap + ts.y };
        }
        return m_icon ? is : ts;                            // one of them, or {0, 0} for an empty button
    }

    // measure: "how much space do I need?" = content group + padding (padding is added by Widget::measure)
    sf::Vector2f Button::measureContent(sf::Vector2f avail) {
        if (m_icon) m_icon->measure(avail);                 // fills the desired size of the icon, used below
        return contentSize();
    }

    void Button::arrange(sf::FloatRect r) {
        Widget::arrange(r);                                 // stores m_rect
        layoutContent();
        rebuildShape();
    }

    // The icon + text group is centered inside the button (inside padding).
    void Button::layoutContent() {
        if (!m_icon && !m_text) return;

        const sf::Vector2f is = iconExtent();
        const sf::Vector2f ts = textExtent();

        // Text origin for a slot of size `ts` whose top-left corner is `slot`: the ink box is centered
        // inside the slot, so the visible letters are centered, not the invisible line box.
        const sf::FloatRect ink = textInk();
        auto textPosFor = [&](sf::Vector2f slot) {
            return slot + (ts - ink.size) / 2.f - ink.position;
            };
        const sf::Vector2f total = contentSize();

        const sf::Vector2f innerPos{ m_rect.position.x + m_padding.l, m_rect.position.y + m_padding.t };
        const sf::Vector2f innerSize{ m_rect.size.x - padHorizontal(), m_rect.size.y - padVertical() };
        const sf::Vector2f origin{ innerPos.x + (innerSize.x - total.x) / 2.f,
                                   innerPos.y + (innerSize.y - total.y) / 2.f };

        if (m_icon && m_text) {
            const bool horizontal = m_iconPlacement == IconPos::Left || m_iconPlacement == IconPos::Right;
            const bool iconFirst = m_iconPlacement == IconPos::Left || m_iconPlacement == IconPos::Top;

            const sf::Vector2f firstSize = iconFirst ? is : ts;
            const sf::Vector2f secondSize = iconFirst ? ts : is;
            sf::Vector2f firstPos, secondPos;

            if (horizontal) {                               // along X; centered across Y
                firstPos = { origin.x,                         origin.y + (total.y - firstSize.y) / 2.f };
                secondPos = { origin.x + firstSize.x + m_gap,   origin.y + (total.y - secondSize.y) / 2.f };
            }
            else {                                        // along Y; centered across X
                firstPos = { origin.x + (total.x - firstSize.x) / 2.f,   origin.y };
                secondPos = { origin.x + (total.x - secondSize.x) / 2.f,  origin.y + firstSize.y + m_gap };
            }

            m_icon->arrange(sf::FloatRect(iconFirst ? firstPos : secondPos, is));
            m_text->setPosition(textPosFor(iconFirst ? secondPos : firstPos));
        }
        else if (m_icon) {
            m_icon->arrange(sf::FloatRect(origin, is));
        }
        else {
            m_text->setPosition(textPosFor(origin));
        }
    }

    // SFML has no rounded rectangle, so it is built from points: 4 corners, each an arc.
    // The same shape also draws the border (as an inner outline).
    void Button::rebuildShape() {
        const float w = m_rect.size.x;
        const float h = m_rect.size.y;
        m_shape.setPosition(m_rect.position);

        const float r = std::min(m_radius, std::min(w, h) / 2.f);

        std::vector<sf::Vector2f> pts;
        auto add = [&pts](sf::Vector2f p) {
            if (!pts.empty()) {                             // skip duplicates: they appear when the radius
                sf::Vector2f d = p - pts.back();            // equals half of a side (pill shape) and would
                if (d.x * d.x + d.y * d.y < 1e-4f) return;  // break the outline calculation
            }
            pts.push_back(p);
            };

        if (r <= 0.f) {
            add({ 0.f, 0.f });
            add({ w,   0.f });
            add({ w,   h });
            add({ 0.f, h });
        }
        else {
            constexpr int   kSegments = 6;                  // segments per corner
            constexpr float kPi = 3.14159265358979f;

            // arc centers, clockwise from top-left, and the starting angle of each arc (degrees)
            const sf::Vector2f centers[4] = { { r, r },{ w - r, r },{ w - r, h - r },{ r, h - r } };
            const float startAngle[4] = { 180.f, 270.f, 0.f, 90.f };

            for (int c = 0; c < 4; ++c) {
                for (int s = 0; s <= kSegments; ++s) {
                    float a = (startAngle[c] + 90.f * static_cast<float>(s) / kSegments) * kPi / 180.f;
                    add({ centers[c].x + r * std::cos(a), centers[c].y + r * std::sin(a) });
                }
            }
        }

        if (pts.size() > 1) {                               // the last point may coincide with the first
            sf::Vector2f d = pts.front() - pts.back();
            if (d.x * d.x + d.y * d.y < 1e-4f) pts.pop_back();
        }

        m_shape.setPointCount(pts.size());
        for (std::size_t i = 0; i < pts.size(); ++i)
            m_shape.setPoint(i, pts[i]);

        m_shape.setOutlineThickness(-m_borderThickness);    // negative = drawn inside, size unchanged
        m_shape.setOutlineColor(m_borderColor);
    }
}