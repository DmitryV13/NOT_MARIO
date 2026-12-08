#pragma once

using namespace sf;

#include "ui/widgets/WidgetT.h"

// Widget that displays a texture (or a part of it).
//
// Size rules (width / height set through the usual Size):
//   both not set (Content)         -> natural size of the image * scale()
//   one is Fixed/Percent, other
//   not set                        -> the other side follows the image aspect ratio
//   both set (Fixed/Percent/Fill)  -> fit() decides how the image sits inside the widget
//   one side is Fill, other not set-> the other side = natural size * scale()
//
// The texture is not owned and not copied: it must outlive the widget.
namespace ui
{
    class Image : public WidgetT<Image> {
    public:
        // How the image is placed when the widget rectangle differs from the image size:
        enum class Fit {
            Stretch,   // fill the whole rectangle, aspect ratio is ignored (image may be distorted)
            Contain,   // fit entirely inside, aspect ratio kept (empty bars may remain)
            Cover,     // fill the whole rectangle, aspect ratio kept (the overflow is cropped)
            None       // natural size * scale(), centered (may overflow the rectangle)
        };

        Image() = default;
        explicit Image(const sf::Texture& texture);         // so that add<Image>(texture) works

        const char* kind() const override { return "Image"; }

        // ---------- content ----------
        Image& img(const sf::Texture& texture);             // also resets region()
        Image& region(sf::IntRect rect);                    // show only a part of the texture (atlas)

        // ---------- size / look ----------
        Image& fit(Fit f);
        Image& scale(float factor);                         // natural-size multiplier (Content size and Fit::None)
        Image& tint(sf::Color c);                           // multiplies the image color; alpha = opacity

        Image& multiframe(bool on, int frames_number = 1);
        Image& frequency(float freq);

        void draw(sf::RenderTarget& t) override;
        void arrange(sf::FloatRect r) override;
        void update(float dt) override;

    protected:
        sf::Vector2f measureContent(sf::Vector2f availInner) override;

    private:
        sf::IntRect sourceRect() const;                      // region() clamped to the texture, or the whole texture
        sf::Vector2f naturalSize() const;                    // size of sourceRect() in pixels
        void layoutSprite();                                 // computes position, scale and cropping

        std::optional<sf::Sprite> m_sprite;                  // sf::Sprite has no default constructor in SFML 3
        std::optional<sf::IntRect> m_region;
        Fit m_fit = Fit::Contain;
        float m_scale = 1.f;
        sf::Color m_tint = sf::Color::White;
        bool m_ready = false;                                // true when layoutSprite() produced something drawable
        bool m_frames = false;
        int m_frames_number = 0;
        float m_last_dt = 0.f;
        float m_update_frame_frequecy = 1.f;
    };
}