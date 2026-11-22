#include "stdafx.h"
#include "ui/new/UIManager.h"

UIManager::UIManager(sf::Vector2f size)
    : m_root(std::make_unique<Root>()), m_size(size) {
}

UIManager::~UIManager() = default;

Root& UIManager::root() { return *m_root; }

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
    }
}

void UIManager::draw(sf::RenderTarget& target) {
    m_root->draw(target);
    if (m_debug) m_root->drawDebug(target);
}
