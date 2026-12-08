#pragma once

using namespace sf;

#include "ui/widgets/Box.h"
#include "ui/widgets/Root.h"
#include "ui/widgets/Image.h"

// Single entry point for the game's UI:
//  - owns the root of the tree
//  - window registry by name + stack of open windows (Esc closes the topmost one)
//  - deferred action queue (for safe structural changes to the tree)
//  - frame order: deferred actions -> update -> layout -> draw
namespace ui
{
    class UIManager {
    public:
        explicit UIManager(sf::Vector2f size = { 900.f, 600.f });
        ~UIManager();

        UIManager(const UIManager&) = delete;
        UIManager& operator=(const UIManager&) = delete;

        Root& root();

        // ---------- finding widgets by id ----------
        // A widget gets its id with .id("name"). The search goes through the whole tree, hidden windows
        // included; the FIRST match wins, so keep ids unique (or search inside one window).
        // The result is nullptr when nothing is found, or (findAs) when the widget has another type.
        Widget* find(const std::string& id);
        Widget* find(const std::string& windowName, const std::string& id);   // only inside that window

        template <class T>
        T* findAs(const std::string& id) { return dynamic_cast<T*>(find(id)); }

        template <class T>
        T* findAs(const std::string& windowName, const std::string& id) {
            return dynamic_cast<T*>(find(windowName, id));
        }

        // ---------- Windows ----------
        // Creates a full-screen overlay + a centered panel of the specified size. The window is initially hidden.
        // Returns the PANEL: add content to it. If the name is already taken, returns the existing one.
        Box& createWindow(const std::string& name, sf::Vector2f size,
            sf::Color dim = sf::Color(0, 0, 0, 140));

        // nullptr if no such window exists.
        Box* getWindow(const std::string& name);
        bool isWindowOpen(const std::string& name) const;

        // Open and bring to the front.
        void openWindow(const std::string& name);
        void hideWindow(const std::string& name);
        void toggleWindow(const std::string& name);
        void closeAll();
        // Close the topmost open window.
        void closeTop();
        bool anyOpen();

        // Destroy the entire window (deferred). All stored pointers to its widgets
        // become invalid afterwards.
        void removeWindow(const std::string& name);

        // ---------- background image ----------
        // An image under all windows, always the size of the screen (it follows window resizing).
        // One background at a time: calling setBackground again replaces the image.
        // The texture is NOT copied: it must outlive the background.
        // It changes the tree, so it is applied at the start of the next update (safe to call from callbacks).
        // The background doesn't react to the mouse: clicks pass through it.
        void setBackground(const sf::Texture& texture, ui::Image::Fit fit = ui::Image::Fit::Cover,
            sf::Color tint = sf::Color::White);
        void clearBackground();
        ui::Image* background() { return m_background; }            // to tweak it later (tint, fit); nullptr until it is applied

        // ---------- Deferred actions ----------
        // Any operation that changes the TREE STRUCTURE (creating/deleting/reordering widgets) from callbacks
        // must be performed via post: it will execute at the beginning of the next update, when no traversal is in progress.
        void post(std::function<void()> action);

        // ---------- Game cycle ----------
        void resize(float width, float height);
        bool handleEvent(const sf::Event& e);
        void update(float dt);
        void draw(sf::RenderTarget& target);
        void refreshHover();

        void setDebug(bool on) { m_debug = on; }
        void toggleDebug() { m_debug = !m_debug; }
        bool debug() const { return m_debug; }
        int layoutCount() const { return m_layoutCount; }
        sf::Vector2f size() const { return m_size; }

    private:
        struct Win {
            // Overlay (root layer)
            Box* overlay = nullptr;
            // The window itself (inside)
            Box* panel = nullptr;
        };

        // Remove windows that were closed "bypassing" the window stack.
        void syncOpenWindows();

        std::unique_ptr<Root> m_root;
        ui::Image* m_background = nullptr;                          // owned by the tree (a child of the root)
        sf::Vector2f m_size;
        std::unordered_map<std::string, Win> m_windows;
        // Opening order; the last window is on top.
        std::vector<std::string> m_open;
        std::vector<std::function<void()>> m_queue;
        bool m_debug = false;
        int m_layoutCount = 0;
        std::optional<sf::Vector2i> m_mousePos;
    };
}