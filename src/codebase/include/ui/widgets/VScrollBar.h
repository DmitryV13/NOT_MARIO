#pragma once

using namespace sf;

// Vertical scrollbar logic and drawing. It is NOT a widget: it is owned by a widget that shows
// scrollable content, which tells it where the track is and how big the content is.
//
// The owner:
//   1. calls setTrack(...) and setMetrics(...) after every layout,
//   2. forwards mouse events to handleMouse(...) and the wheel to handleWheel(...),
//   3. reads offset() to know how far the content is scrolled (in pixels),
//   4. calls draw(...) after the content (the bar sits beside the content, never over it).
namespace ui
{
    class VScrollBar {
    public:
        void setTrack(const sf::FloatRect& track) { m_track = track; }
        void setMetrics(float viewHeight, float contentHeight);   // visible height / total content height
        void setColors(sf::Color track, sf::Color thumb) { m_trackColor = track; m_thumbColor = thumb; }

        float offset() const { return m_offset; }                 // content shift in pixels, 0..maxOffset()
        void setOffset(float offset);                             // clamped
        void scrollBy(float delta) { setOffset(m_offset + delta); }
        float maxOffset() const { return std::max(0.f, m_content - m_view); }
        bool dragging() const { return m_dragging; }

        // Press / drag / release on the track and the thumb. Returns true when the event was used.
        bool handleMouse(const sf::Event& e);

        // Wheel scrolling when the mouse is over `area`; `step` = pixels per wheel notch.
        bool handleWheel(const sf::Event& e, const sf::FloatRect& area, float step);

        void draw(sf::RenderTarget& t) const;

    private:
        sf::FloatRect thumbRect() const;

        sf::FloatRect m_track;
        float m_view = 0.f;
        float m_content = 0.f;
        float m_offset = 0.f;

        sf::Color m_trackColor{ 225, 225, 225 };
        sf::Color m_thumbColor{ 150, 150, 150 };

        bool m_dragging = false;
        float m_grab = 0.f;                                       // where inside the thumb it was grabbed
    };
}