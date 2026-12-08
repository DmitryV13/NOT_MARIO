#pragma once

using namespace sf;

// Restricts drawing to `area` (UI coordinates) while the object is alive and restores the
// previous view when it is destroyed:
//
//     {
//         ClipScope clip(target, textArea);
//         ... draw text, it is cut at the edges of textArea ...
//     }                                  // the view is restored here
//
// Assumes the current view maps UI coordinates 1:1 to window pixels (the UI view).
// Works by shrinking the viewport of a view to the area.
namespace ui
{
    class ClipScope {
    public:
        ClipScope(sf::RenderTarget& target, const sf::FloatRect& area)
            : m_target(target), m_previous(target.getView()) {
            const sf::Vector2f size(target.getSize());
            const sf::Vector2i p0 = target.mapCoordsToPixel(area.position);
            const sf::Vector2i p1 = target.mapCoordsToPixel(area.position + area.size);

            sf::View clip(area);                                // shows exactly this rectangle, 1:1
            clip.setViewport(sf::FloatRect(
                { static_cast<float>(p0.x) / size.x, static_cast<float>(p0.y) / size.y },
                { static_cast<float>(p1.x - p0.x) / size.x, static_cast<float>(p1.y - p0.y) / size.y }));
            m_target.setView(clip);
        }

        ~ClipScope() { m_target.setView(m_previous); }

        ClipScope(const ClipScope&) = delete;
        ClipScope& operator=(const ClipScope&) = delete;

    private:
        sf::RenderTarget& m_target;
        sf::View m_previous;
    };
}