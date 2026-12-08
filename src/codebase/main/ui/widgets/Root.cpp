#include "stdafx.h"
#include "ui/widgets/Root.h"

namespace ui
{
    void Root::updateLayout(sf::Vector2f size) {
        s_layouting = true;
        measure(size);
        arrange(sf::FloatRect({ 0.f, 0.f }, size));
        s_layouting = false;
        m_dirty = false;
    }

    void Root::bringToFront(Widget* w) {
        auto it = std::find_if(m_children.begin(), m_children.end(),
            [w](const std::unique_ptr<Widget>& c) { return c.get() == w; });
        if (it == m_children.end()) return;

        std::rotate(it, std::next(it), m_children.end());
        invalidate();
    }

    void Root::sendToBack(Widget* w) {
        auto it = std::find_if(m_children.begin(), m_children.end(),
            [w](const std::unique_ptr<Widget>& c) { return c.get() == w; });
        if (it == m_children.end()) return;

        // the found child becomes the first one
        std::rotate(m_children.begin(), it, std::next(it));
        invalidate();
    }

    void Root::remove(Widget* w) {
        auto it = std::find_if(m_children.begin(), m_children.end(),
            [w](const std::unique_ptr<Widget>& c) { return c.get() == w; });
        if (it == m_children.end()) return;

        m_children.erase(it);
        invalidate();
    }

    sf::Vector2f Root::measureContent(sf::Vector2f avail) {
        for (auto& c : m_children)
            if (c->isVisible()) c->measure(avail);
        // The root size is set externally (window size).
        return { 0.f, 0.f };
    }

    void Root::arrangeChildren(sf::FloatRect in) {
        for (auto& c : m_children) {
            if (!c->isVisible()) continue;
            sf::Vector2f d = c->desired();
            Insets m = c->getMargin();
            c->arrange(sf::FloatRect({ in.position.x + m.l, in.position.y + m.t }, d));
        }
    }
}