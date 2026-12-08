#include "stdafx.h"
#include "ui/UIManager.h"

namespace ui
{
    // ---------------------------------------------------------------------
    // background image
    // ---------------------------------------------------------------------
    namespace {

        constexpr const char* kBackgroundId = "__background";       // reserved id: don't use it for your own widgets

    } // namespace


    UIManager::UIManager(sf::Vector2f size)
        : m_root(std::make_unique<Root>()), m_size(size) {
    }

    UIManager::~UIManager() = default;

    Root& UIManager::root() { return *m_root; }

    // ---------------------------------------------------------------------
    // finding widgets
    // ---------------------------------------------------------------------
    Widget* UIManager::find(const std::string& id) {
        return m_root->find(id);
    }

    Widget* UIManager::find(const std::string& windowName, const std::string& id) {
        auto it = m_windows.find(windowName);
        if (it == m_windows.end()) return nullptr;
        return it->second.overlay->find(id);                    // the overlay itself has the id == windowName
    }

    Box& UIManager::createWindow(const std::string& name, sf::Vector2f size, sf::Color dim) {
        auto found = m_windows.find(name);
        if (found != m_windows.end()) return *found->second.panel;

        Box& overlay = m_root->add<Box>();
        overlay.id(name)
            .width(Size::percent(100)).height(Size::percent(100))
            .justify(Justify::Center).align(Align::Center)
            .background(dim).blockInput(true)
            .visible(false);

        Box& panel = overlay.add<Box>(Box::Dir::Column);
        panel.width(Size::px(size.x)).height(Size::px(size.y))
            .background(sf::Color(59, 66, 73, 240)).blockInput(true);

        Win w;
        w.overlay = &overlay;
        w.panel = &panel;
        m_windows[name] = w;
        return panel;
    }

    Box* UIManager::getWindow(const std::string& name) {
        auto it = m_windows.find(name);
        return it == m_windows.end() ? nullptr : it->second.panel;
    }

    bool UIManager::isWindowOpen(const std::string& name) const {
        auto it = m_windows.find(name);
        return it != m_windows.end() && it->second.overlay->isVisible();
    }

    void UIManager::openWindow(const std::string& name) {
        auto it = m_windows.find(name);
        if (it == m_windows.end()) return;

        Box* overlay = it->second.overlay;
        overlay->visible(true);
        post([this, overlay] { m_root->bringToFront(overlay); });

        m_open.erase(std::remove(m_open.begin(), m_open.end(), name), m_open.end());
        m_open.push_back(name);
    }

    void UIManager::hideWindow(const std::string& name) {
        auto it = m_windows.find(name);
        if (it == m_windows.end()) return;

        it->second.overlay->visible(false);
        m_open.erase(std::remove(m_open.begin(), m_open.end(), name), m_open.end());
    }

    void UIManager::toggleWindow(const std::string& name) {
        if (isWindowOpen(name)) hideWindow(name);
        else openWindow(name);
    }

    void UIManager::closeAll() {
        const auto open = m_open;
        for (const auto& name : open) hideWindow(name);
    }

    void UIManager::closeTop() {
        syncOpenWindows();
        if (!m_open.empty()) hideWindow(m_open.back());
    }

    bool UIManager::anyOpen() {
        syncOpenWindows();
        return !m_open.empty();
    }

    void UIManager::removeWindow(const std::string& name) {
        post([this, name] {
            auto it = m_windows.find(name);
            if (it == m_windows.end()) return;

            m_root->remove(it->second.overlay);
            m_windows.erase(it);
            syncOpenWindows();
            });
    }

    void UIManager::syncOpenWindows() {
        m_open.erase(std::remove_if(m_open.begin(), m_open.end(),
            [this](const std::string& n) {
                auto it = m_windows.find(n);
                return it == m_windows.end() || !it->second.overlay->isVisible();
            }), m_open.end());
    }

    void UIManager::post(std::function<void()> action) {
        m_queue.push_back(std::move(action));
    }

    void UIManager::resize(float width, float height) {
        m_size = { width, height };
        m_root->invalidate();
    }

    bool UIManager::handleEvent(const sf::Event& e) {
        if (const auto* mv = e.getIf<sf::Event::MouseMoved>()) m_mousePos = mv->position;
        else if (const auto* pr = e.getIf<sf::Event::MouseButtonPressed>()) m_mousePos = pr->position;
        else if (const auto* rl = e.getIf<sf::Event::MouseButtonReleased>()) m_mousePos = rl->position;
        if (const auto* key = e.getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::Escape && anyOpen()) {
                closeTop();
                return true;
            }
        }
        return m_root->handleEvent(e);
    }

    void UIManager::update(float dt) {
        // 1) Deferred actions. Any new post calls made from within them will be processed in the next frame.
        auto pending = std::move(m_queue);
        m_queue.clear();
        for (auto& action : pending) action();

        // Windows may have been hidden directly.
        syncOpenWindows();

        // 2) Data / text / animations
        m_root->update(dt);

        // 3) Run layout only if something has changed.
        if (m_root->dirty()) {
            m_root->updateLayout(m_size);
            ++m_layoutCount;
            refreshHover();
        }
    }

    void UIManager::draw(sf::RenderTarget& target) {
        m_root->draw(target);
        if (m_debug) m_root->drawDebug(target);
    }

    void UIManager::refreshHover() {
        if (!m_mousePos) return;
        const sf::Event moved(sf::Event::MouseMoved{ *m_mousePos });
        m_root->handleEvent(moved);
    }

    void UIManager::setBackground(const sf::Texture& texture, Image::Fit fit, sf::Color tint) {
        const sf::Texture* tex = &texture;
        post([this, tex, fit, tint] {
            if (!m_background) {                                // created once, then reused
                m_background = &m_root->add<Image>();
                m_background->id(kBackgroundId)
                    .width(Size::percent(100)).height(Size::percent(100));
            }
            m_background->img(*tex).fit(fit).tint(tint);
            m_root->sendToBack(m_background);                   // under every window, also under the ones created earlier
            });
    }

    void UIManager::clearBackground() {
        post([this] {
            if (!m_background) return;
            m_root->remove(m_background);
            m_background = nullptr;
            });
    }
}