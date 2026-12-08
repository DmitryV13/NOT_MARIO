#pragma once

using namespace sf;

#include "ui/widgets/Binding.h"
#include "ui/widgets/WidgetT.h"

// Resource bar (HP, mana ...) made of up to three images:
//
//     back  - the frame / background          (optional, drawn first)
//     fill  - the resource itself             (the only required one, drawn in the middle)
//     front - decoration over everything      (optional, drawn last)
//
// The fill is never stretched: it keeps its proportions and is CROPPED, so it shows only the part
// that matches value / max (e.g. 40% of its length). The scale applies to all the images.
//
// CALIBRATION. All offsets are in "design pixels": pixels of the original images at scale 1.
// They are multiplied by the scale, so values found once work at any scale.
//   - the back image is the reference (at backOffset, default 0, 0);
//   - fillOffset / frontOffset move the image relative to the top-left corner of the back image;
//   - fillCentered / frontCentered first center the image over the back image, the offset is then
//     added on top (a small nudge);
//   - without a back image, the fill is the reference.
// showLayers(true) outlines the three images, which makes the calibration easy.
//
// The bar is display-only: it doesn't react to the mouse. The textures are NOT owned and must outlive it.
namespace ui
{
    class Bar : public WidgetT<Bar> {
    public:
        // The direction in which the bar GROWS when the value increases.
        enum class Direction {
            Right,      // anchored at the left edge, grows to the right (default)
            Left,       // anchored at the right edge, grows to the left
            Up,         // anchored at the bottom edge, grows upward
            Down        // anchored at the top edge, grows downward
        };

        Bar() = default;

        const char* kind() const override { return "Bar"; }

        // ---------- images ----------
        // `region`: use only a part of the texture (an atlas); empty = the whole texture.
        Bar& fillImg(const sf::Texture& texture, std::optional<sf::IntRect> region = std::nullopt);
        Bar& backImg(const sf::Texture& texture, std::optional<sf::IntRect> region = std::nullopt);
        Bar& frontImg(const sf::Texture& texture, std::optional<sf::IntRect> region = std::nullopt);

        // ---------- value ----------
        Bar& range(float minValue, float maxValue);             // default: 0 .. 100
        Bar& value(float v);                                    // clamped to the range
        float getValue() const { return m_value; }

        // The bar polls `source` every frame (or at most once per `interval` seconds) and shows the returned
        // value. Only a CHANGED value does any work. See Binding.h.
        //     hpBar.range(0, 100).bind([this] { return player.hp; });
        Bar& bind(std::function<float()> source, float interval = 0.f);
        Bar& unbind();

        // ---------- look / calibration ----------
        Bar& scale(float factor);                               // applies to ALL the images; default: 1
        Bar& direction(Direction d);                            // default: Right
        Bar& backOffset(sf::Vector2f offset);                   // design pixels
        Bar& fillOffset(sf::Vector2f offset);                   // design pixels, relative to the back image
        Bar& frontOffset(sf::Vector2f offset);                  // design pixels, relative to the back image
        Bar& fillCentered(bool on);                             // center the fill over the back image first
        Bar& frontCentered(bool on);                            // center the front image over the back image first
        Bar& fillTint(sf::Color c);                             // multiplies the fill color (e.g. red when low)
        Bar& showLayers(bool on);                               // outlines of the three images (calibration aid)

        void update(float dt) override;                          // polls the binding
        void draw(sf::RenderTarget& t) override;
        void arrange(sf::FloatRect r) override;

    protected:
        sf::Vector2f measureContent(sf::Vector2f availInner) override;

    private:
        // One image: sf::Sprite has no default constructor in SFML 3, so it exists only when a texture is set.
        struct Layer {
            std::optional<sf::Sprite> sprite;
            std::optional<sf::IntRect> region;
        };

        // Positions of the images in design pixels (before the scale).
        struct Design {
            sf::Vector2f back;
            sf::Vector2f fill;
            sf::Vector2f front;
            sf::Vector2f origin;                                 // top-left corner of everything
            sf::Vector2f size;                                   // size of everything
        };

        static sf::IntRect sourceOf(const Layer& layer);         // the used part of the texture, clamped to it
        static sf::Vector2f sizeOf(const Layer& layer);          // size of sourceOf() in pixels (0 without an image)
        static void setLayer(Layer& layer, const sf::Texture& texture, std::optional<sf::IntRect> region);

        Design design() const;
        void placeLayers();                                      // positions and scales the sprites (after a layout)
        void updateFill();                                       // crop + position of the fill for the current value
        void applyValue(float v);
        float ratio() const;                                     // value as 0..1

        Layer m_back;
        Layer m_fill;
        Layer m_front;

        float m_min = 0.f;
        float m_max = 100.f;
        float m_value = 0.f;
        Binding<float> m_binding;

        float m_scale = 1.f;
        Direction m_direction = Direction::Right;
        sf::Vector2f m_backOffset{ 0.f, 0.f };
        sf::Vector2f m_fillOffset{ 0.f, 0.f };
        sf::Vector2f m_frontOffset{ 0.f, 0.f };
        bool m_fillCentered = false;
        bool m_frontCentered = false;
        sf::Color m_fillTint = sf::Color::White;
        bool m_showLayers = false;

        sf::Vector2f m_fillPos;                                  // screen position of the UNcropped fill (set by placeLayers)
        bool m_fillVisible = false;                              // false when the value is 0 (nothing to draw)
    };
}