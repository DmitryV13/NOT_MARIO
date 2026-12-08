#include "stdafx.h"
#include "ui/widgets/Box.h"

namespace ui
{
    Box::Box(Dir dir) : m_dir(dir) {}

    const char* Box::kind() const {
        return m_dir == Dir::Row ? "Box(Row)" : "Box(Column)";
    }

    // any change affecting layout triggers invalidate
    Box& Box::justify(Justify j) {
        if (m_justify != j) { m_justify = j; invalidate(); }
        return *this;
    }

    Box& Box::align(Align a) {
        if (m_align != a) { m_align = a; invalidate(); }
        return *this;
    }

    Box& Box::gap(float g) {
        if (m_gap != g) { m_gap = g; invalidate(); }
        return *this;
    }

    Box& Box::background(sf::Color c) {
        m_bg = c;
        return *this;
    }

    Box& Box::blockInput(bool b) {
        m_block = b;
        return *this;
    }

    bool Box::handleEvent(const sf::Event& e) {
        if (!m_visible) return false;
        if (Widget::handleEvent(e)) return true;

        sf::Vector2f p;
        if (m_block && mousePos(e, p) && m_rect.contains(p)) return true;
        return false;
    }

    void Box::draw(sf::RenderTarget& t) {
        if (!m_visible) return;

        if (m_bg.a > 0) {
            sf::RectangleShape r(m_rect.size);
            r.setPosition(m_rect.position);
            r.setFillColor(m_bg);
            t.draw(r);
        }
        Widget::draw(t);
    }

    // PASS 1: measure
    sf::Vector2f Box::measureContent(sf::Vector2f avail) {
        const bool isRow = m_dir == Dir::Row;

        float totalAlong = 0.f;   // total space all children take ALONG the container's direction
        float maxAcross = 0.f;    // size of the largest child ACROSS (perpendicular to) the direction
        int   visibleCount = 0;

        for (auto& c : m_children) {
            if (!c->isVisible()) continue;                  // hidden children take no space

            sf::Vector2f childSize = c->measure(avail);     // ask the child: "how much space do you need?"
            Insets margin = c->getMargin();

            // child size including its outer margins
            float childAlong = isRow ? childSize.x + margin.l + margin.r
                : childSize.y + margin.t + margin.b;
            float childAcross = isRow ? childSize.y + margin.t + margin.b
                : childSize.x + margin.l + margin.r;

            totalAlong += childAlong;                       // along: sum up
            maxAcross = std::max(maxAcross, childAcross);   // across: take the largest
            ++visibleCount;
        }
        if (visibleCount > 1) totalAlong += m_gap * (visibleCount - 1);   // gaps between children

        // assemble the result in (x, y) order
        return isRow ? sf::Vector2f{ totalAlong, maxAcross }
        : sf::Vector2f{ maxAcross, totalAlong };
    }

    // PASS 2: arrange
    void Box::arrangeChildren(sf::FloatRect in) {
        const bool row = m_dir == Dir::Row;
        const float availMain = row ? in.size.x : in.size.y;
        const float availCross = row ? in.size.y : in.size.x;

        std::vector<Widget*> kids;
        for (auto& c : m_children)
            if (c->isVisible()) kids.push_back(c.get());
        if (kids.empty()) return;
        const float count = static_cast<float>(kids.size());

        // main == true -> main axis. "Horizontal" is (row == main).
        auto spec = [&](Widget* c, bool main) { return (row == main) ? c->getWidth() : c->getHeight(); };
        auto desir = [&](Widget* c, bool main) { sf::Vector2f d = c->desired(); return (row == main) ? d.x : d.y; };
        auto mStart = [&](Widget* c, bool main) { Insets m = c->getMargin(); return (row == main) ? m.l : m.t; };
        auto mSum = [&](Widget* c, bool main) { Insets m = c->getMargin(); return (row == main) ? m.l + m.r : m.t + m.b; };

        // steps 1-2: how much space is taken by fixed sizes, and the sum of Fill weights
        float used = 0.f, weights = 0.f;
        for (auto* k : kids) {
            used += mSum(k, true);
            Size s = spec(k, true);
            if (s.mode == Size::Mode::Fill) weights += s.value;
            else used += desir(k, true);
        }
        used += m_gap * (count - 1.f);

        // step 3: split the remainder between Fill children by weight
        float freeSpace = std::max(0.f, availMain - used);
        float perWeight = weights > 0.f ? freeSpace / weights : 0.f;
        if (weights > 0.f) freeSpace = 0.f;         // Fill consumed everything: justify has nothing to distribute

        // step 4: justify distributes whatever is left
        float pos = 0.f, extra = 0.f;
        switch (m_justify) {
        case Justify::Start:        break;
        case Justify::Center:       pos = freeSpace / 2.f; break;
        case Justify::End:          pos = freeSpace; break;
        case Justify::SpaceBetween: extra = count > 1.f ? freeSpace / (count - 1.f) : 0.f; break;
        case Justify::SpaceAround:  extra = freeSpace / count; pos = extra / 2.f; break;
        }

        // step 5: place the children; align works on the cross axis
        for (auto* k : kids) {
            const Align a = k->getAlignSelf().value_or(m_align);
            Size ms = spec(k, true);
            float mainLen = ms.mode == Size::Mode::Fill ? perWeight * ms.value : desir(k, true);

            Size cs = spec(k, false);
            float crossSpace = availCross - mSum(k, false);
            bool stretch = cs.mode == Size::Mode::Fill ||
                (a == Align::Stretch && cs.mode == Size::Mode::Content);
            float crossLen = std::max(0.f, stretch ? crossSpace : desir(k, false));

            float off = 0.f;
            if (a == Align::Center)   off = (crossSpace - crossLen) / 2.f;
            else if (a == Align::End) off = crossSpace - crossLen;

            float mainPos = pos + mStart(k, true);
            float crossPos = off + mStart(k, false);

            sf::FloatRect r = row
                ? sf::FloatRect({ in.position.x + mainPos,  in.position.y + crossPos }, { mainLen,  crossLen })
                : sf::FloatRect({ in.position.x + crossPos, in.position.y + mainPos }, { crossLen, mainLen });

            k->arrange(r);
            pos += mainLen + mSum(k, true) + m_gap + extra;
        }
    }
}