#pragma once

namespace ui
{
    struct Size {
        enum class Mode { Fixed, Percent, Fill, Content };
        Mode mode = Mode::Content;
        float value = 0;

        static Size px(float v) { return { Mode::Fixed, v }; }
        static Size percent(float v) { return { Mode::Percent, v }; }
        static Size fill(float w = 1) { return { Mode::Fill, w }; }   // weight for free space
        static Size content() { return { Mode::Content, 0 }; }
    };

    struct Insets {
        float l = 0, t = 0, r = 0, b = 0;

        Insets() = default;
        Insets(float all) : l(all), t(all), r(all), b(all) {}
        Insets(float h, float v) : l(h), t(v), r(h), b(v) {}
        Insets(float hl, float vt, float hr, float vb) : l(hl), t(vt), r(hr), b(vb) {}
    };

    enum class Align { Start, Center, End, Stretch };

    enum class Justify { Start, Center, End, SpaceBetween, SpaceAround };
}