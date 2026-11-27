#pragma once

using namespace sf;

#include "ui/new/WidgetT.h"
#include "ui/new/Binding.h"

// Slider: a track with a draggable thumb. The value lies between a minimum and a maximum
// (optionally in steps). The part of the track from the minimum to the thumb is "filled".
//
// Click anywhere on the track to jump there, then drag to fine-tune.
// Horizontal: the minimum is on the left. Vertical: the minimum is at the bottom.
class GSlider : public WidgetT<GSlider> {
public:
    enum class Orientation { Horizontal, Vertical };

    GSlider() = default;

    const char* kind() const override { return "GSlider"; }

    // ---------- value ----------
    GSlider& range(float minValue, float maxValue);          // default: 0 .. 100
    GSlider& step(float s);                                  // 0 = continuous (default)

    // Programmatic change: clamped to the range and snapped to the step; onChange is NOT called.
    GSlider& value(float v);
    float getValue() const { return m_value; }

    GSlider& readOnly(bool on);                              // shows the value, the user can't change it

    // ---------- look ----------
    GSlider& orientation(Orientation o);                     // default: Horizontal
    GSlider& preferredLength(float length);                  // length when the size is "by content" (default 200)
    GSlider& trackThickness(float thickness);                // default: 6
    GSlider& thumbSize(float diameter);                      // default: 18
    GSlider& trackColor(sf::Color c);                        // default: gray
    GSlider& fillColor(sf::Color c);                         // min..thumb part, default: blue
    GSlider& thumbColor(sf::Color fill, sf::Color outline = sf::Color(70, 70, 70));

    // ---------- callback ----------
    // The new value is known only while the user drags, so it is passed as a parameter.
    // Called every time the value actually changes (not on every mouse move).
    GSlider& onChange(std::function<void(float)> cb);

    // ---------- binding to the game state ----------
    // The slider polls `source` every frame (or at most once per `interval` seconds) and moves to the
    // returned value when it CHANGES. onChange is NOT called for it (it is the game's own value).
    // While the user drags the thumb the binding is paused; afterwards the slider is synchronized again.
    // Together with onChange this gives a two-way link:
    //     slider.bind([&]{ return settings.volume; }).onChange([&](float v){ settings.volume = v; });
    // With readOnly(true) it is a display (e.g. a health bar).
    GSlider& bind(std::function<float()> source, float interval = 0.f);
    GSlider& unbind();

    bool handleEvent(const sf::Event& e) override;
    void update(float dt) override;                          // polls the binding
    void draw(sf::RenderTarget& t) override;

protected:
    sf::Vector2f measureContent(sf::Vector2f availInner) override;

private:
    sf::FloatRect innerRect() const;                         // widget rectangle minus padding
    std::pair<float, float> axis() const;                    // thumb center coordinate for min and for max
    float normalized() const;                                // value as 0..1
    sf::Vector2f thumbCenter() const;
    float valueFromPoint(sf::Vector2f p) const;              // value under a mouse position
    float snap(float v) const;                               // clamp to the range + apply the step
    void applyValue(float v, bool notify);

    float m_min = 0.f;
    float m_max = 100.f;
    float m_value = 0.f;
    float m_step = 0.f;
    bool m_readOnly = false;
    bool m_dragging = false;

    Orientation m_orientation = Orientation::Horizontal;
    float m_length = 200.f;
    float m_trackThickness = 6.f;
    float m_thumbSize = 18.f;

    sf::Color m_trackColor{ 120, 120, 120 };
    sf::Color m_fillColor{ 40, 110, 220 };                   // blue
    sf::Color m_thumbFill = sf::Color::White;
    sf::Color m_thumbOutline{ 70, 70, 70 };

    std::function<void(float)> m_onChange;
    Binding<float> m_binding;
};