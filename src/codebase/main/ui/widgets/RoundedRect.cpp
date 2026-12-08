#include "stdafx.h"
#include "ui/widgets/RoundedRect.h"

namespace ui
{
    void makeRoundedRect(sf::ConvexShape& shape, sf::Vector2f size, float radius) {
        const float w = std::max(0.f, size.x);
        const float h = std::max(0.f, size.y);
        const float r = std::clamp(radius, 0.f, std::min(w, h) / 2.f);

        std::vector<sf::Vector2f> pts;
        auto add = [&pts](sf::Vector2f p) {
            if (!pts.empty()) {                                 // skip a point equal to the previous one
                const sf::Vector2f d = p - pts.back();
                if (d.x * d.x + d.y * d.y < 1e-4f) return;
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
            constexpr int   kSegments = 8;                      // segments per corner
            constexpr float kPi = 3.14159265358979f;

            // arc centers, clockwise from the top-left corner, and the starting angle of each arc (degrees)
            const sf::Vector2f centers[4] = { { r, r },{ w - r, r },{ w - r, h - r },{ r, h - r } };
            const float startAngle[4] = { 180.f, 270.f, 0.f, 90.f };

            for (int c = 0; c < 4; ++c) {
                for (int s = 0; s <= kSegments; ++s) {
                    const float a = (startAngle[c] + 90.f * static_cast<float>(s) / kSegments) * kPi / 180.f;
                    add({ centers[c].x + r * std::cos(a), centers[c].y + r * std::sin(a) });
                }
            }
        }

        if (pts.size() > 1) {                                   // the last point may coincide with the first
            const sf::Vector2f d = pts.front() - pts.back();
            if (d.x * d.x + d.y * d.y < 1e-4f) pts.pop_back();
        }

        shape.setPointCount(pts.size());
        for (std::size_t i = 0; i < pts.size(); ++i)
            shape.setPoint(i, pts[i]);
    }
}