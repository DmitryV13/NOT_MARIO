#include "stdafx.h"
#include "ui/widgets/VScrollBar.h"

namespace ui
{
    namespace {

        constexpr float kMinThumb = 20.f;       // smallest thumb height

        sf::Color darker(sf::Color c) {
            auto f = [](std::uint8_t v) { return static_cast<std::uint8_t>(v * 3 / 4); };
            return sf::Color(f(c.r), f(c.g), f(c.b), c.a);
        }

    } // namespace

    void VScrollBar::setMetrics(float viewHeight, float contentHeight) {
        m_view = std::max(0.f, viewHeight);
        m_content = std::max(0.f, contentHeight);
        m_offset = std::clamp(m_offset, 0.f, maxOffset());        // the content may have shrunk
    }

    void VScrollBar::setOffset(float offset) {
        m_offset = std::clamp(offset, 0.f, maxOffset());
    }

    sf::FloatRect VScrollBar::thumbRect() const {
        if (m_content <= m_view || m_content <= 0.f) return m_track;   // everything is visible: full thumb

        const float h = std::clamp(m_track.size.y * m_view / m_content,
            std::min(kMinThumb, m_track.size.y), m_track.size.y);
        const float maxOff = maxOffset();
        const float t = maxOff > 0.f ? m_offset / maxOff : 0.f;
        return sf::FloatRect({ m_track.position.x, m_track.position.y + (m_track.size.y - h) * t },
            { m_track.size.x, h });
    }

    bool VScrollBar::handleMouse(const sf::Event& e) {
        if (const auto* pr = e.getIf<sf::Event::MouseButtonPressed>()) {
            const sf::Vector2f p(pr->position);
            if (pr->button != sf::Mouse::Button::Left || !m_track.contains(p)) return false;

            const sf::FloatRect thumb = thumbRect();
            if (thumb.contains(p)) {                              // grab the thumb
                m_dragging = true;
                m_grab = p.y - thumb.position.y;
            }
            else {                                              // click on the track: scroll by a page
                scrollBy(p.y < thumb.position.y ? -m_view : m_view);
            }
            return true;
        }

        if (const auto* mv = e.getIf<sf::Event::MouseMoved>()) {
            if (!m_dragging) return false;

            // The release may never arrive (e.g. the window was hidden while dragging):
            // don't follow the mouse when the button is not actually held.
            if (!sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
                m_dragging = false;
                return false;
            }

            const float travel = m_track.size.y - thumbRect().size.y;
            if (travel > 0.f) {
                const float t = std::clamp((static_cast<float>(mv->position.y) - m_grab - m_track.position.y) / travel,
                    0.f, 1.f);
                m_offset = t * maxOffset();
            }
            return true;
        }

        if (const auto* rl = e.getIf<sf::Event::MouseButtonReleased>()) {
            if (rl->button == sf::Mouse::Button::Left && m_dragging) {
                m_dragging = false;
                return true;
            }
        }
        return false;
    }

    bool VScrollBar::handleWheel(const sf::Event& e, const sf::FloatRect& area, float step) {
        const auto* wh = e.getIf<sf::Event::MouseWheelScrolled>();
        if (!wh || wh->wheel != sf::Mouse::Wheel::Vertical) return false;
        if (!area.contains(sf::Vector2f(wh->position))) return false;

        scrollBy(-wh->delta * step);                              // wheel up = content moves down
        return true;
    }

    void VScrollBar::draw(sf::RenderTarget& t) const {
        sf::RectangleShape track(m_track.size);
        track.setPosition(m_track.position);
        track.setFillColor(m_trackColor);
        t.draw(track);

        const sf::FloatRect thumb = thumbRect();
        sf::RectangleShape thumbShape(thumb.size);
        thumbShape.setPosition(thumb.position);
        thumbShape.setFillColor(m_dragging ? darker(m_thumbColor) : m_thumbColor);
        t.draw(thumbShape);
    }
}