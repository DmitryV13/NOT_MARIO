#include "stdafx.h"
#include "ui/widgets/Bar.h"

namespace ui
{
    void Bar::setLayer(Layer& layer, const sf::Texture& texture, std::optional<sf::IntRect> region) {
        if (layer.sprite) layer.sprite->setTexture(texture, true);
        else layer.sprite.emplace(texture);
        layer.region = region;
    }

    Bar& Bar::fillImg(const sf::Texture& texture, std::optional<sf::IntRect> region) {
        setLayer(m_fill, texture, region);
        invalidate();                                           // the size of the bar changes
        return *this;
    }

    Bar& Bar::backImg(const sf::Texture& texture, std::optional<sf::IntRect> region) {
        setLayer(m_back, texture, region);
        invalidate();
        return *this;
    }

    Bar& Bar::frontImg(const sf::Texture& texture, std::optional<sf::IntRect> region) {
        setLayer(m_front, texture, region);
        invalidate();
        return *this;
    }

    // The part of the texture that is really used: the region (clamped, never outside of the texture)
    // or the whole texture.
    sf::IntRect Bar::sourceOf(const Layer& layer) {
        if (!layer.sprite) return {};
        const sf::Vector2i ts(layer.sprite->getTexture().getSize());
        if (!layer.region) return sf::IntRect({ 0, 0 }, ts);

        const int x = std::clamp(layer.region->position.x, 0, ts.x);
        const int y = std::clamp(layer.region->position.y, 0, ts.y);
        const int w = std::clamp(layer.region->size.x, 0, ts.x - x);
        const int h = std::clamp(layer.region->size.y, 0, ts.y - y);
        return sf::IntRect({ x, y }, { w, h });
    }

    sf::Vector2f Bar::sizeOf(const Layer& layer) {
        return sf::Vector2f(sourceOf(layer).size);
    }

    // ---------------------------------------------------------------------
    // value
    // ---------------------------------------------------------------------
    float Bar::ratio() const {
        const float span = m_max - m_min;
        return span > 0.f ? std::clamp((m_value - m_min) / span, 0.f, 1.f) : 0.f;
    }

    Bar& Bar::range(float minValue, float maxValue) {
        if (minValue > maxValue) std::swap(minValue, maxValue);
        m_min = minValue;
        m_max = maxValue;
        m_value = std::clamp(m_value, m_min, m_max);
        updateFill();
        return *this;
    }

    Bar& Bar::value(float v) {
        applyValue(v);
        return *this;
    }

    // Only the crop of the fill changes with the value: no layout is needed.
    void Bar::applyValue(float v) {
        v = std::clamp(v, m_min, m_max);
        if (v == m_value) return;
        m_value = v;
        updateFill();
    }

    Bar& Bar::bind(std::function<float()> source, float interval) {
        m_binding.set(std::move(source), interval);
        return *this;
    }

    Bar& Bar::unbind() {
        m_binding.clear();
        return *this;
    }

    void Bar::update(float dt) {
        if (!m_visible) return;

        float v = 0.f;
        if (m_binding.poll(dt, v)) applyValue(v);
    }

    // ---------------------------------------------------------------------
    // look / calibration
    // ---------------------------------------------------------------------
    Bar& Bar::scale(float factor) {
        m_scale = std::max(0.01f, factor);
        invalidate();
        return *this;
    }

    Bar& Bar::direction(Direction d) {
        m_direction = d;
        updateFill();
        return *this;
    }

    Bar& Bar::backOffset(sf::Vector2f offset) { m_backOffset = offset;  invalidate(); return *this; }
    Bar& Bar::fillOffset(sf::Vector2f offset) { m_fillOffset = offset;  invalidate(); return *this; }
    Bar& Bar::frontOffset(sf::Vector2f offset) { m_frontOffset = offset; invalidate(); return *this; }
    Bar& Bar::fillCentered(bool on) { m_fillCentered = on;    invalidate(); return *this; }
    Bar& Bar::frontCentered(bool on) { m_frontCentered = on;   invalidate(); return *this; }

    Bar& Bar::fillTint(sf::Color c) {
        m_fillTint = c;
        updateFill();
        return *this;
    }

    Bar& Bar::showLayers(bool on) {
        m_showLayers = on;
        return *this;
    }

    // ---------------------------------------------------------------------
    // layout. The positions are first computed in DESIGN pixels (the pixels of the images at scale 1),
    // and only then multiplied by the scale: this way the scale moves and resizes ALL the images together.
    // ---------------------------------------------------------------------
    Bar::Design Bar::design() const {
        const sf::Vector2f B = sizeOf(m_back);
        const sf::Vector2f F = sizeOf(m_fill);
        const sf::Vector2f T = sizeOf(m_front);

        Design d;
        d.back = m_backOffset;

        // the reference box: the back image, or the fill when there is no back image
        const sf::Vector2f ref = m_back.sprite ? B : F;
        d.fill = d.back + (m_fillCentered ? (ref - F) / 2.f : sf::Vector2f(0.f, 0.f)) + m_fillOffset;
        d.front = d.back + (m_frontCentered ? (ref - T) / 2.f : sf::Vector2f(0.f, 0.f)) + m_frontOffset;

        // the bounding box of everything: offsets may be negative, so the box doesn't start at (0, 0)
        bool any = false;
        sf::Vector2f lo, hi;
        auto include = [&](sf::Vector2f pos, sf::Vector2f size) {
            if (size.x <= 0.f || size.y <= 0.f) return;
            if (!any) { lo = pos; hi = pos + size; any = true; return; }
            lo.x = std::min(lo.x, pos.x);
            lo.y = std::min(lo.y, pos.y);
            hi.x = std::max(hi.x, pos.x + size.x);
            hi.y = std::max(hi.y, pos.y + size.y);
            };
        include(d.back, B);
        include(d.fill, F);
        include(d.front, T);

        d.origin = any ? lo : sf::Vector2f(0.f, 0.f);
        d.size = any ? hi - lo : sf::Vector2f(0.f, 0.f);
        return d;
    }

    // PASS 1: the bar is as big as all its images together, at the current scale.
    sf::Vector2f Bar::measureContent(sf::Vector2f /*availInner*/) {
        return design().size * m_scale;
    }

    // PASS 2: the bar sits in the top-left corner of the inner area (use the parent's "align" to move it).
    void Bar::arrange(sf::FloatRect r) {
        Widget::arrange(r);
        placeLayers();
    }

    void Bar::placeLayers() {
        const Design d = design();
        const sf::Vector2f origin{ m_rect.position.x + m_padding.l, m_rect.position.y + m_padding.t };

        // design position -> screen position (whole pixels keep pixel art crisp)
        auto toScreen = [&](sf::Vector2f p) {
            return sf::Vector2f{ origin.x + (p.x - d.origin.x) * m_scale, origin.y + (p.y - d.origin.y) * m_scale };
            };
        auto place = [&](Layer& layer, sf::Vector2f designPos) {
            if (!layer.sprite) return;
            const sf::Vector2f p = toScreen(designPos);
            layer.sprite->setTextureRect(sourceOf(layer));
            layer.sprite->setScale({ m_scale, m_scale });
            layer.sprite->setPosition({ std::round(p.x), std::round(p.y) });
            };

        place(m_back, d.back);
        place(m_front, d.front);

        m_fillPos = toScreen(d.fill);                           // the fill is placed by updateFill() (it depends on the crop)
        updateFill();
    }

    // ---------------------------------------------------------------------
    // the fill: crop the texture, never stretch it
    // ---------------------------------------------------------------------
    // Only the source pixels that correspond to the value are shown, the scale stays the same,
    // so the proportions are kept. The cropped side depends on the direction: the bar is anchored
    // at the opposite edge.
    void Bar::updateFill() {
        m_fillVisible = false;
        if (!m_fill.sprite) return;

        const sf::IntRect src = sourceOf(m_fill);
        if (src.size.x <= 0 || src.size.y <= 0) return;

        const bool horizontal = m_direction == Direction::Right || m_direction == Direction::Left;
        const int full = horizontal ? src.size.x : src.size.y;                   // length of the image in pixels
        const int shown = std::clamp(static_cast<int>(std::lround(ratio() * static_cast<float>(full))), 0, full);
        if (shown == 0) return;                                                  // value 0: nothing to draw

        sf::IntRect crop = src;
        sf::Vector2f pos = m_fillPos;
        const float hidden = static_cast<float>(full - shown) * m_scale;         // length of the cut part on the screen

        switch (m_direction) {
        case Direction::Right:                                  // keep the left part
            crop.size.x = shown;
            break;
        case Direction::Left:                                   // keep the right part, anchored at the right edge
            crop.position.x = src.position.x + full - shown;
            crop.size.x = shown;
            pos.x += hidden;
            break;
        case Direction::Down:                                   // keep the top part
            crop.size.y = shown;
            break;
        case Direction::Up:                                     // keep the bottom part, anchored at the bottom edge
            crop.position.y = src.position.y + full - shown;
            crop.size.y = shown;
            pos.y += hidden;
            break;
        }

        m_fill.sprite->setTextureRect(crop);
        m_fill.sprite->setScale({ m_scale, m_scale });
        m_fill.sprite->setPosition({ std::round(pos.x), std::round(pos.y) });
        m_fill.sprite->setColor(m_fillTint);
        m_fillVisible = true;
    }

    // ---------------------------------------------------------------------
    // drawing: back, fill, front
    // ---------------------------------------------------------------------
    void Bar::draw(sf::RenderTarget& t) {
        if (!m_visible) return;

        if (m_back.sprite) t.draw(*m_back.sprite);
        if (m_fill.sprite && m_fillVisible) t.draw(*m_fill.sprite);
        if (m_front.sprite) t.draw(*m_front.sprite);

        if (m_showLayers) {                                     // calibration aid: green = back, red = fill, blue = front
            auto frame = [&](sf::FloatRect r, sf::Color color) {
                sf::RectangleShape shape(r.size);
                shape.setPosition(r.position);
                shape.setFillColor(sf::Color::Transparent);
                shape.setOutlineThickness(-1.f);
                shape.setOutlineColor(color);
                t.draw(shape);
                };
            if (m_back.sprite)  frame(m_back.sprite->getGlobalBounds(), sf::Color::Green);
            if (m_front.sprite) frame(m_front.sprite->getGlobalBounds(), sf::Color::Blue);
            if (m_fill.sprite)  frame({ m_fillPos, sizeOf(m_fill) * m_scale }, sf::Color::Red);   // the whole, uncropped fill
        }
    }
}