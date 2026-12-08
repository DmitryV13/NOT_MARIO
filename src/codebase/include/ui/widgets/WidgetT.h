#pragma once

#include "ui/widgets/Widget.h"

// CRTP wrapper (width()/height()/padding()/visible()... return the derived type)
namespace ui
{
    template <class D>
    class WidgetT : public Widget {
    public:
        D& width(Size s) { m_width = s;  invalidate(); return self(); }
        D& height(Size s) { m_height = s; invalidate(); return self(); }
        D& margin(Insets i) { m_margin = i; invalidate(); return self(); }
        D& padding(Insets i) { m_padding = i; invalidate(); return self(); }
        D& alignSelf(Align a) { m_alignSelf = a; invalidate(); return self(); }
        D& id(std::string s) { m_id = std::move(s); return self(); }
        D& visible(bool v) { if (m_visible != v) { m_visible = v; invalidate(); } return self(); }
    private:
        D& self() { return static_cast<D&>(*this); }
    };
}