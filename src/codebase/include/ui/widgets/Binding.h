#pragma once

#include <functional>
#include <optional>
#include <utility>

// Connects a widget to the game state: polls a function and reports when its value CHANGED.
// The widget owns a Binding<T>, calls poll() from its update(), and applies the value only when
// poll() returns true. So an unchanged value costs one function call and nothing else.
//
//     Binding<int> b;
//     b.set([&]{ return player.money; });            // every frame
//     b.set([&]{ return player.money; }, 0.1f);      // at most once per 0.1 s
//     int v;
//     if (b.poll(dt, v)) show(v);                    // only when money changed
namespace ui
{
    template <class T>
    class Binding {
    public:
        // interval: seconds between polls, 0 = every frame.
        void set(std::function<T()> source, float interval = 0.f) {
            m_source = std::move(source);
            m_interval = interval > 0.f ? interval : 0.f;
            m_timer = m_interval;                          // the first poll happens immediately
            m_last.reset();                                // the first value is always reported
        }

        void clear() {
            m_source = nullptr;
            m_last.reset();
        }

        bool active() const { return static_cast<bool>(m_source); }

        // Forget the last value: the next poll reports the current value again, even if it did not change.
        // Call it after the widget was changed by something else (the user), so that it is
        // synchronized with the source again.
        void resync() {
            m_last.reset();
            m_timer = m_interval;
        }

        // Call every frame. Returns true and writes the value to `out` only when it differs from the last one.
        bool poll(float dt, T& out) {
            if (!m_source) return false;

            if (m_interval > 0.f) {
                m_timer += dt;
                if (m_timer < m_interval) return false;
                m_timer = 0.f;
            }

            T value = m_source();
            if (m_last && *m_last == value) return false;

            m_last = value;
            out = std::move(value);
            return true;
        }

    private:
        std::function<T()> m_source;
        std::optional<T> m_last;
        float m_interval = 0.f;
        float m_timer = 0.f;
    };
}