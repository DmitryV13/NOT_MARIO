#include "stdafx.h"
#include "ui/widgets/Slider.h"

namespace ui
{
    // ---------------------------------------------------------------------
    // value
    // ---------------------------------------------------------------------
    Slider& Slider::range(float minValue, float maxValue) {
        if (minValue > maxValue) std::swap(minValue, maxValue);
        m_min = minValue;
        m_max = maxValue;
        m_value = snap(m_value);                                // keep the current value inside the new range
        return *this;
    }

    Slider& Slider::step(float s) {
        m_step = std::max(0.f, s);
        m_value = snap(m_value);
        return *this;
    }

    Slider& Slider::value(float v) {
        m_value = snap(v);                                      // no callback: only user input calls it
        return *this;
    }

    Slider& Slider::readOnly(bool on) {
        m_readOnly = on;
        if (on) m_dragging = false;
        return *this;
    }

    // Clamps to [min, max] and rounds to the nearest step. The maximum stays reachable even when
    // (max - min) is not a multiple of the step (0..10 with step 3 gives 0, 3, 6, 9 and 10).
    float Slider::snap(float v) const {
        v = std::clamp(v, m_min, m_max);
        if (m_step > 0.f) {
            float snapped = m_min + std::round((v - m_min) / m_step) * m_step;
            snapped = std::min(snapped, m_max);
            if (std::abs(v - m_max) < std::abs(v - snapped)) snapped = m_max;
            v = snapped;
        }
        return v;
    }

    void Slider::applyValue(float v, bool notify) {
        v = snap(v);
        if (v == m_value) return;                               // nothing changed: no callback
        m_value = v;
        if (notify && m_onChange) m_onChange(m_value);
    }

    // ---------------------------------------------------------------------
    // look
    // ---------------------------------------------------------------------
    Slider& Slider::orientation(Orientation o) {
        if (m_orientation != o) { m_orientation = o; invalidate(); }
        return *this;
    }

    Slider& Slider::preferredLength(float length) {
        m_length = std::max(0.f, length);
        invalidate();
        return *this;
    }

    Slider& Slider::trackThickness(float thickness) {
        m_trackThickness = std::max(1.f, thickness);
        return *this;
    }

    Slider& Slider::thumbSize(float diameter) {
        m_thumbSize = std::max(4.f, diameter);
        invalidate();                                           // the thumb defines the cross size
        return *this;
    }

    Slider& Slider::trackColor(sf::Color c) { m_trackColor = c; return *this; }
    Slider& Slider::fillColor(sf::Color c) { m_fillColor = c;  return *this; }

    Slider& Slider::thumbColor(sf::Color fill, sf::Color outline) {
        m_thumbFill = fill;
        m_thumbOutline = outline;
        return *this;
    }

    Slider& Slider::onChange(std::function<void(float)> cb) {
        m_onChange = std::move(cb);
        return *this;
    }

    Slider& Slider::bind(std::function<float()> source, float interval) {
        m_binding.set(std::move(source), interval);
        return *this;
    }

    Slider& Slider::unbind() {
        m_binding.clear();
        return *this;
    }

    // The user is in control while dragging: the source must not pull the thumb back.
    void Slider::update(float dt) {
        if (!m_visible || m_dragging) return;

        float v = 0.f;
        if (m_binding.poll(dt, v)) m_value = snap(v);           // no callback: this is the game's own value
    }

    // ---------------------------------------------------------------------
    // measure: length along the slider, thumb diameter across it
    // ---------------------------------------------------------------------
    sf::Vector2f Slider::measureContent(sf::Vector2f /*availInner*/) {
        const float cross = std::max(m_thumbSize, m_trackThickness);
        return m_orientation == Orientation::Horizontal ? sf::Vector2f{ m_length, cross }
        : sf::Vector2f{ cross, m_length };
    }

    // ---------------------------------------------------------------------
    // geometry (computed from m_rect, nothing is cached)
    // ---------------------------------------------------------------------
    sf::FloatRect Slider::innerRect() const {
        return sf::FloatRect({ m_rect.position.x + m_padding.l, m_rect.position.y + m_padding.t },
            { m_rect.size.x - padHorizontal(), m_rect.size.y - padVertical() });
    }

    // The thumb center travels between these two coordinates, so the thumb never leaves the widget.
    // first = where value == min, second = where value == max.
    std::pair<float, float> Slider::axis() const {
        const sf::FloatRect in = innerRect();
        const float r = m_thumbSize / 2.f;

        if (m_orientation == Orientation::Horizontal)
            return { in.position.x + r, in.position.x + in.size.x - r };               // min on the left
        return { in.position.y + in.size.y - r, in.position.y + r };                   // min at the bottom
    }

    float Slider::normalized() const {
        const float span = m_max - m_min;
        return span > 0.f ? (m_value - m_min) / span : 0.f;
    }

    sf::Vector2f Slider::thumbCenter() const {
        const sf::FloatRect in = innerRect();
        const auto [a0, a1] = axis();
        const float along = a0 + (a1 - a0) * normalized();

        return m_orientation == Orientation::Horizontal
            ? sf::Vector2f{ along, in.position.y + in.size.y / 2.f }
        : sf::Vector2f{ in.position.x + in.size.x / 2.f, along };
    }

    float Slider::valueFromPoint(sf::Vector2f p) const {
        const auto [a0, a1] = axis();
        float t = 0.f;
        if (a1 != a0) {
            const float along = m_orientation == Orientation::Horizontal ? p.x : p.y;
            t = std::clamp((along - a0) / (a1 - a0), 0.f, 1.f);     // works for both directions of the axis
        }
        return snap(m_min + t * (m_max - m_min));
    }

    // ---------------------------------------------------------------------
    // events: press (on the track too) -> drag -> release
    // ---------------------------------------------------------------------
    bool Slider::handleEvent(const sf::Event& e) {
        if (!m_visible) return false;

        if (const auto* pr = e.getIf<sf::Event::MouseButtonPressed>()) {
            const sf::Vector2f p(pr->position);
            if (pr->button == sf::Mouse::Button::Left && m_rect.contains(p)) {
                if (!m_readOnly) {
                    m_dragging = true;
                    applyValue(valueFromPoint(p), true);        // a click on the track jumps there
                }
                return true;                                    // consumed, also in read-only mode
            }
            return false;
        }

        if (const auto* mv = e.getIf<sf::Event::MouseMoved>()) {
            if (!m_dragging) return false;

            // The release may never arrive (e.g. the window was hidden while dragging):
            // don't follow the mouse when the button is not actually held.
            if (!sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
                m_dragging = false;
                return false;
            }
            applyValue(valueFromPoint(sf::Vector2f(mv->position)), true);
            return true;                                        // the mouse is busy dragging
        }

        if (const auto* rl = e.getIf<sf::Event::MouseButtonReleased>()) {
            if (rl->button == sf::Mouse::Button::Left && m_dragging) {
                m_dragging = false;
                return true;
            }
        }
        return false;
    }

    // ---------------------------------------------------------------------
    // drawing: track, filled part, thumb
    // ---------------------------------------------------------------------
    void Slider::draw(sf::RenderTarget& t) {
        if (!m_visible) return;

        const sf::FloatRect in = innerRect();
        const bool horizontal = m_orientation == Orientation::Horizontal;
        const float thick = std::min(m_trackThickness, horizontal ? in.size.y : in.size.x);
        const sf::Vector2f c = thumbCenter();

        // track: along the whole inner area, centered across
        const sf::Vector2f trackPos = horizontal
            ? sf::Vector2f{ in.position.x, in.position.y + (in.size.y - thick) / 2.f }
        : sf::Vector2f{ in.position.x + (in.size.x - thick) / 2.f, in.position.y };

        sf::RectangleShape track(horizontal ? sf::Vector2f{ in.size.x, thick } : sf::Vector2f{ thick, in.size.y });
        track.setPosition(trackPos);
        track.setFillColor(m_trackColor);
        t.draw(track);

        // filled part: from the minimum end to the thumb center
        const float fillLen = horizontal ? c.x - in.position.x
            : (in.position.y + in.size.y) - c.y;
        if (fillLen > 0.f) {
            sf::RectangleShape fill(horizontal ? sf::Vector2f{ fillLen, thick } : sf::Vector2f{ thick, fillLen });
            fill.setPosition(horizontal ? trackPos : sf::Vector2f{ trackPos.x, c.y });
            fill.setFillColor(m_fillColor);
            t.draw(fill);
        }

        // thumb
        const float r = m_thumbSize / 2.f;
        sf::CircleShape thumb(r);
        thumb.setOrigin({ r, r });
        thumb.setPosition(c);
        thumb.setFillColor(m_thumbFill);
        thumb.setOutlineThickness(-2.f);                        // negative = inside, the size stays m_thumbSize
        thumb.setOutlineColor(m_thumbOutline);
        t.draw(thumb);
    }
}