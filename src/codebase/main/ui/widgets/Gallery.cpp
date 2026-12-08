#include "stdafx.h"
#include "ui/widgets/Gallery.h"

namespace ui
{
    // ---------------------------------------------------------------------
    // content
    // ---------------------------------------------------------------------
    // add<T>() puts the image into the tree: it gets a parent (so invalidate() reaches the root),
    // the gallery owns it, and find()/dump() see it.
    Image& Gallery::addImage(const sf::Texture& texture) {
        return add<Image>(texture);
    }

    // ---------------------------------------------------------------------
    // switching. Only the index changes: all the children are already arranged,
    // so nothing has to be laid out again.
    // ---------------------------------------------------------------------
    void Gallery::nextImg() {
        const int n = count();
        if (n > 0) m_index = (m_index + 1) % n;
    }

    void Gallery::previousImg() {
        const int n = count();
        if (n > 0) m_index = (m_index - 1 + n) % n;
    }

    void Gallery::imgAt(int i) {
        if (i >= 0 && i < count()) m_index = i;
    }

    Widget* Gallery::current() const {
        if (m_children.empty()) return nullptr;
        const int i = std::clamp(m_index, 0, count() - 1);   // the children may have been removed
        return m_children[i].get();
    }

    // ---------------------------------------------------------------------
    // PASS 1: measure. The gallery is as big as its biggest child.
    // ---------------------------------------------------------------------
    sf::Vector2f Gallery::measureContent(sf::Vector2f availInner) {
        sf::Vector2f size{ 0.f, 0.f };
        for (auto& c : m_children) {
            const sf::Vector2f d = c->measure(availInner);   // measure() is public, measureContent() is not
            size.x = std::max(size.x, d.x);
            size.y = std::max(size.y, d.y);
        }
        return size;
    }

    // ---------------------------------------------------------------------
    // PASS 2: arrange. Every child gets the whole inner area (the image then fits itself into it).
    // ---------------------------------------------------------------------
    void Gallery::arrangeChildren(sf::FloatRect inner) {
        for (auto& c : m_children) c->arrange(inner);
    }

    // ---------------------------------------------------------------------
    // events, time, drawing: only for the current child
    // ---------------------------------------------------------------------
    bool Gallery::handleEvent(const sf::Event& e) {
        if (!m_visible) return false;
        Widget* c = current();
        return c && c->handleEvent(e);
    }

    void Gallery::update(float dt) {
        if (!m_visible) return;
        if (Widget* c = current()) c->update(dt);            // hidden images don't animate
    }

    void Gallery::draw(sf::RenderTarget& t) {
        if (!m_visible) return;
        if (Widget* c = current()) c->draw(t);
    }
}