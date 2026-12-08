#include "stdafx.h"
#include "ui/widgets/Separator.h"

namespace ui
{
    namespace {

        constexpr float kDefaultLength = 100.f;    // length when the size is "by content" and the parent doesn't stretch

    } // namespace

    Separator::Separator() {
        m_shape.setFillColor(m_color);
    }

    // ---------------------------------------------------------------------
    // settings
    // ---------------------------------------------------------------------
    Separator& Separator::orientation(Orientation o) {
        if (m_orientation == o) return *this;
        m_orientation = o;
        applyLength();                                          // the length moves to the other axis
        invalidate();
        return *this;
    }

    Separator& Separator::length(float len) {
        m_length = std::max(0.f, len);
        m_hasLength = true;
        applyLength();
        return *this;
    }

    // Fixes the size along the line and releases the other axis (it is the thickness: "by content").
    void Separator::applyLength() {
        if (!m_hasLength) return;

        if (m_orientation == Orientation::Horizontal) {
            m_width = Size::px(m_length);
            m_height = Size::content();
        }
        else {
            m_height = Size::px(m_length);
            m_width = Size::content();
        }
        invalidate();
    }

    Separator& Separator::thickness(float t) {
        m_thickness = std::max(0.f, t);
        invalidate();                                           // the thickness is the size across the line
        return *this;
    }

    Separator& Separator::color(sf::Color c) {
        m_color = c;
        m_shape.setFillColor(c);
        return *this;
    }

    Separator& Separator::borderRadius(float r) {
        m_radius = std::max(0.f, r);
        rebuildShape();
        return *this;
    }

    // ---------------------------------------------------------------------
    // PASS 1: measure: the thickness across the line, a default length along it
    // ---------------------------------------------------------------------
    sf::Vector2f Separator::measureContent(sf::Vector2f /*availInner*/) {
        return m_orientation == Orientation::Horizontal ? sf::Vector2f{ kDefaultLength, m_thickness }
        : sf::Vector2f{ m_thickness, kDefaultLength };
    }

    // ---------------------------------------------------------------------
    // PASS 2: arrange
    // ---------------------------------------------------------------------
    void Separator::arrange(sf::FloatRect r) {
        Widget::arrange(r);                                     // stores m_rect
        rebuildShape();
    }

    // The line fills the inner area along its direction and is centered across it.
    void Separator::rebuildShape() {
        const sf::Vector2f innerPos{ m_rect.position.x + m_padding.l, m_rect.position.y + m_padding.t };
        const sf::Vector2f innerSize{ std::max(0.f, m_rect.size.x - padHorizontal()), std::max(0.f, m_rect.size.y - padVertical()) };

        const bool horizontal = m_orientation == Orientation::Horizontal;
        const float th = std::min(m_thickness, horizontal ? innerSize.y : innerSize.x);

        sf::Vector2f size, pos;
        if (horizontal) {
            size = { innerSize.x, th };
            pos = { innerPos.x, innerPos.y + (innerSize.y - th) / 2.f };
        }
        else {
            size = { th, innerSize.y };
            pos = { innerPos.x + (innerSize.x - th) / 2.f, innerPos.y };
        }

        makeRoundedRect(m_shape, size, m_radius);               // radius 0 = a plain rectangle
        m_shape.setPosition({ std::round(pos.x), std::round(pos.y) });   // whole pixels keep the line crisp
    }

    // ---------------------------------------------------------------------
    // drawing
    // ---------------------------------------------------------------------
    void Separator::draw(sf::RenderTarget& t) {
        if (!m_visible) return;
        t.draw(m_shape);
    }
}