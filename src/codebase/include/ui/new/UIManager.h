#pragma once

using namespace sf;

#include "ui/new/Box.h"
#include "ui/new/Root.h"

// Single entry point for the game's UI:
//  - owns the root of the tree
//  - window registry by name + stack of open windows (Esc closes the topmost one)
//  - deferred action queue (for safe structural changes to the tree)
//  - frame order: deferred actions -> update -> layout -> draw
class UIManager {
public:
    explicit UIManager(sf::Vector2f size = { 900.f, 600.f });
    ~UIManager();

    UIManager(const UIManager&) = delete;
    UIManager& operator=(const UIManager&) = delete;

    Root& root();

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
    // Close the topmost open window.
    void closeTop();
    bool anyOpen();

    // Destroy the entire window (deferred). All stored pointers to its widgets
    // become invalid afterwards.
    void removeWindow(const std::string& name);

    // ---------- Deferred actions ----------
    // Any operation that changes the TREE STRUCTURE (creating/deleting/reordering widgets) from callbacks
    // must be performed via post: it will execute at the beginning of the next update, when no traversal is in progress.
    void post(std::function<void()> action);

    // ---------- Game cycle ----------
    void resize(float width, float height);
    bool handleEvent(const sf::Event& e);
    void update(float dt);
    void draw(sf::RenderTarget& target);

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
    sf::Vector2f m_size;
    std::unordered_map<std::string, Win> m_windows;
    // Opening order; the last window is on top.
    std::vector<std::string> m_open;
    std::vector<std::function<void()>> m_queue;
    bool m_debug = false;
    int m_layoutCount = 0;
};