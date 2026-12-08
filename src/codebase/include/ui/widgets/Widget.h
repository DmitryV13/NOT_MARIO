#pragma once

using namespace sf;

#include "ui/enums/CommonEnums.h"

namespace ui
{
    inline bool mousePos(const sf::Event& e, sf::Vector2f& p) {
        if (const auto* m = e.getIf<sf::Event::MouseMoved>()) {
            p = sf::Vector2f(m->position);
            return true;
        }
        if (const auto* m = e.getIf<sf::Event::MouseButtonPressed>()) {
            p = sf::Vector2f(m->position);
            return true;
        }
        if (const auto* m = e.getIf<sf::Event::MouseButtonReleased>()) {
            p = sf::Vector2f(m->position);
            return true;
        }
        return false;
    }

    class Widget {
    public:
        virtual ~Widget() = default;
        virtual const char* kind() const { return "Widget"; }

        // --- Tree: the parent owns its children via unique_ptr ---
        template <class T, class... A>
        T& add(A&&... a) {
            auto p = std::make_unique<T>(std::forward<A>(a)...);
            T& ref = *p;
            Widget& base = *p;
            base.m_parent = this;
            m_children.push_back(std::move(p));
            invalidate();
            return ref;
        }

        Widget* find(const std::string& id);

        template <class T>
        T* findAs(const std::string& id) {
            return dynamic_cast<T*>(find(id));
        }

        // --- invalidate: "something has changed" -> mark the ROOT as dirty ---
        void invalidate();
        bool dirty() const { return m_dirty; }

        // --- getters (used by the container to read child properties) ---
        Size getWidth() const { return m_width; }
        Size getHeight() const { return m_height; }
        Insets getMargin() const { return m_margin; }
        Insets getPadding() const { return m_padding; }
        std::optional<Align> getAlignSelf() const { return m_alignSelf; }
        Vector2f desired() const { return m_desired; }
        bool isVisible() const { return m_visible; }
        bool isEffectivelyVisible() const {
            for (const Widget* w = this; w; w = w->m_parent)
                if (!w->m_visible) return false;
            return true;
        }
        FloatRect rect() const { return m_rect; }

        // --- PASS 1: measure (bottom-up) "how much space do I need?" ---
        // avail = space provided by the parent. The result includes padding but excludes margin.
        Vector2f measure(Vector2f avail);

        // --- PASS 2: arrange (top-down) "here is your rectangle" ---
        virtual void arrange(FloatRect r);

        // --- events / updates / rendering: regular recursion ---
        virtual bool handleEvent(const sf::Event& e);
        virtual void update(float dt);
        virtual void draw(sf::RenderTarget& t);

        void drawDebug(sf::RenderTarget& t, int depth = 0);
        void dump(std::ostream& os, int depth = 0) const;

    protected:
        virtual Vector2f measureContent(Vector2f /*availInner*/) { return { 0, 0 }; }
        virtual void arrangeChildren(FloatRect /*inner*/) {}

        float padHorizontal() const { return m_padding.l + m_padding.r; }
        float padVertical() const { return m_padding.t + m_padding.b; }

        static float resolve(Size s, float content, float avail);

        Widget* m_parent = nullptr;
        std::vector<std::unique_ptr<Widget>> m_children;
        Size m_width, m_height;
        Insets m_margin, m_padding;
        std::optional<Align> m_alignSelf;
        FloatRect m_rect;
        Vector2f m_desired;
        bool m_visible = true;
        bool m_dirty = true;
        std::string m_id;
        static inline bool s_layouting = false;
    };
}