#include "stdafx.h"
#include "ui/widgets/Image.h"

namespace ui
{
    Image::Image(const sf::Texture& texture) {
        img(texture);
    }

    // Taken by const reference and NOT copied: sf::Sprite keeps a pointer to the texture.
    Image& Image::img(const sf::Texture& texture) {
        if (m_sprite) m_sprite->setTexture(texture, true);
        else m_sprite.emplace(texture);

        m_sprite->setColor(m_tint);
        m_region.reset();
        invalidate();
        return *this;
    }

    Image& Image::region(sf::IntRect rect) {
        const bool sameSize = m_region && m_region->size == rect.size;
        m_region = rect;
        if (sameSize) layoutSprite();
        else invalidate();
        return *this;
    }

    Image& Image::fit(Fit f) {
        if (m_fit != f) {
            m_fit = f;
            invalidate();
        }
        return *this;
    }

    Image& Image::scale(float factor) {
        m_scale = std::max(0.f, factor);
        invalidate();
        return *this;
    }

    Image& Image::tint(sf::Color c) {
        m_tint = c;
        if (m_sprite) m_sprite->setColor(c);
        return *this;
    }

    Image& Image::multiframe(bool on, int frames_number) {
        m_frames_number = frames_number;
        m_frames = on;
        return *this;
    }

    Image& Image::frequency(float freq) {
        m_update_frame_frequecy = freq;
        return *this;
    }

    sf::IntRect Image::sourceRect() const {
        const sf::Vector2i ts(m_sprite->getTexture().getSize());
        if (!m_region) return sf::IntRect({ 0, 0 }, ts);

        // never read outside of the texture
        const int x = std::clamp(m_region->position.x, 0, ts.x);
        const int y = std::clamp(m_region->position.y, 0, ts.y);
        const int w = std::clamp(m_region->size.x, 0, ts.x - x);
        const int h = std::clamp(m_region->size.y, 0, ts.y - y);
        return sf::IntRect({ x, y }, { w, h });
    }

    sf::Vector2f Image::naturalSize() const {
        return sf::Vector2f(sourceRect().size);
    }

    sf::Vector2f Image::measureContent(sf::Vector2f availInner) {
        if (!m_sprite) return { 0.f, 0.f };

        const sf::Vector2f nat = naturalSize() * m_scale;
        if (nat.x <= 0.f || nat.y <= 0.f) return { 0.f, 0.f };

        const float ph = padHorizontal();
        const float pv = padVertical();

        // Content-box size along one axis, if the Size rule determines it without looking at the content.
        auto known = [](Size s, float availOuter, float pad) -> std::optional<float> {
            if (s.mode == Size::Mode::Fixed)   return std::max(0.f, s.value - pad);
            if (s.mode == Size::Mode::Percent) return std::max(0.f, availOuter * s.value / 100.f - pad);
            return std::nullopt;                            // Content or Fill: not known yet
            };
        const auto kw = known(m_width, availInner.x + ph, ph);
        const auto kh = known(m_height, availInner.y + pv, pv);

        // one side is given, the other is "by content": keep the aspect ratio
        if (kw && !kh && m_height.mode == Size::Mode::Content)
            return { *kw, *kw * nat.y / nat.x };
        if (kh && !kw && m_width.mode == Size::Mode::Content)
            return { *kh * nat.x / nat.y, *kh };

        return nat;
    }

    void Image::arrange(sf::FloatRect r) {
        Widget::arrange(r);
        layoutSprite();
    }

    void Image::update(float dt) {
        if (m_frames) {
            //float diff = dt - m_last_dt;
            m_last_dt += dt;
            if (m_last_dt >= m_update_frame_frequecy) {
                auto sr = sourceRect();
                int pos_x = sr.position.x;
                pos_x += sr.size.x;
                if (pos_x >= m_frames_number * sr.size.x) {
                    pos_x = 0;
                }
                m_last_dt = 0;
                region(sf::IntRect({ pos_x, sr.position.y }, sr.size));
            }
        }
    }

    void Image::layoutSprite() {
        m_ready = false;
        if (!m_sprite) return;

        const sf::IntRect src = sourceRect();
        const sf::Vector2f S(src.size);
        if (S.x <= 0.f || S.y <= 0.f) return;

        // area available for the image: the widget rectangle minus padding
        const sf::Vector2f inPos{ m_rect.position.x + m_padding.l, m_rect.position.y + m_padding.t };
        const sf::Vector2f inSize{ m_rect.size.x - padHorizontal(), m_rect.size.y - padVertical() };
        if (inSize.x <= 0.f || inSize.y <= 0.f) return;

        sf::IntRect tex = src;                              // which part of the texture is shown
        sf::Vector2f scl{ 1.f, 1.f };
        sf::Vector2f pos = inPos;

        switch (m_fit) {
        case Fit::Stretch:
            scl = { inSize.x / S.x, inSize.y / S.y };
            break;

        case Fit::Contain: {
            const float s = std::min(inSize.x / S.x, inSize.y / S.y);
            scl = { s, s };
            pos = inPos + (inSize - S * s) / 2.f;           // center inside the free area
            break;
        }

        case Fit::Cover: {
            const float s = std::max(inSize.x / S.x, inSize.y / S.y);

            // the part of the source that stays visible, in source pixels, centered
            const int cw = std::clamp(static_cast<int>(std::lround(inSize.x / s)), 1, src.size.x);
            const int ch = std::clamp(static_cast<int>(std::lround(inSize.y / s)), 1, src.size.y);
            tex = sf::IntRect({ src.position.x + (src.size.x - cw) / 2,
                                src.position.y + (src.size.y - ch) / 2 }, { cw, ch });

            // scale from the cropped (integer) size, so the image fills the area exactly
            scl = { inSize.x / static_cast<float>(cw), inSize.y / static_cast<float>(ch) };
            break;
        }

        case Fit::None:
            scl = { m_scale, m_scale };
            pos = inPos + (inSize - S * m_scale) / 2.f;
            break;
        }

        m_sprite->setTextureRect(tex);
        m_sprite->setScale(scl);
        m_sprite->setPosition({ std::round(pos.x), std::round(pos.y) });
        m_ready = true;
    }

    void Image::draw(sf::RenderTarget& t) {
        if (!m_visible || !m_sprite || !m_ready) return;
        t.draw(*m_sprite);
    }
}