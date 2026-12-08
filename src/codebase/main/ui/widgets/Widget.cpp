#include "stdafx.h"
#include "ui/widgets/Widget.h"

namespace ui
{
    Widget* Widget::find(const string& id) {
        if (m_id == id) return this;
        for (auto& c : m_children)
            if (auto* f = c->find(id)) return f;
        return nullptr;
    }

    // --- invalidate: "something has changed" -> mark the ROOT as dirty ---
    void Widget::invalidate() {
        if (s_layouting) return;
        Widget* r = this;
        while (r->m_parent) r = r->m_parent;
        r->m_dirty = true;
    }

    Vector2f Widget::measure(Vector2f avail) {
        Vector2f inner{ avail.x - padHorizontal(), avail.y - padVertical() };
        Vector2f c = measureContent(inner);
        m_desired = { resolve(m_width, c.x + padHorizontal(), avail.x),
                     resolve(m_height, c.y + padVertical(), avail.y) };
        return m_desired;
    }

    void Widget::arrange(FloatRect r) {
        m_rect = r;
        // Absolute screen coordinates
        arrangeChildren(FloatRect{
            { r.position.x + m_padding.l, r.position.y + m_padding.t },
            { r.size.x - padHorizontal(), r.size.y - padVertical() }
            });
    }

    bool Widget::handleEvent(const Event& e) {
        if (!m_visible) return false;
        for (auto it = m_children.rbegin(); it != m_children.rend(); ++it)
            if ((*it)->handleEvent(e)) return true;
        return false;
    }

    void Widget::update(float dt) {
        if (!m_visible) return;
        for (auto& c : m_children) c->update(dt);
    }

    void Widget::draw(RenderTarget& t) {
        if (!m_visible) return;
        for (auto& c : m_children) c->draw(t);
    }

    void Widget::drawDebug(RenderTarget& t, int depth) {
        if (!m_visible) return;
        static const Color pal[] = { Color::Red, Color::Green, Color::Cyan,
                                    Color::Yellow, Color::Magenta, Color::White };
        RectangleShape r({ m_rect.size.x, m_rect.size.y });
        r.setPosition(Vector2f(m_rect.position.x, m_rect.position.y));
        r.setFillColor(Color::Transparent);
        r.setOutlineThickness(-1);
        r.setOutlineColor(pal[depth % 6]);
        t.draw(r);
        for (auto& c : m_children) c->drawDebug(t, depth + 1);
    }

    void Widget::dump(std::ostream& os, int depth) const {
        os << string(depth * 2, ' ') << kind();
        if (!m_id.empty()) os << " #" << m_id;
        os << "  rect=(" << m_rect.position.x << "," << m_rect.position.y << " " << m_rect.size.x << "x"
            << m_rect.size.y << ")  desired=" << m_desired.x << "x" << m_desired.y
            << (m_visible ? "" : "  [hidden]") << "\n";
        for (auto& c : m_children) c->dump(os, depth + 1);
    }

    float Widget::resolve(Size s, float content, float avail) {
        switch (s.mode) {
        case Size::Mode::Fixed:   return s.value;
        case Size::Mode::Percent: return avail * s.value / 100.f;
        case Size::Mode::Content: return content;
            // The actual size will be assigned by the parent during arrange.
        case Size::Mode::Fill:    return 0;
        }
        return 0;
    }
}