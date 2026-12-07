#include "stdafx.h"
#include "screens/Screen.h"

Screen::Screen(RenderWindow& w): 
	window(w),
	ui({ static_cast<float>(Environment::getScreenWidth()), static_cast<float>(Environment::getScreenHeight()) }) 
{
    // empty
}

void Screen::update() {
	float dt = clock.restart().asSeconds();
	ui.update(dt);
}

void Screen::render() {
	window.clear();
	// window->setView(gameView);
	// game rendering

	// window->setView(uiView);
	// ui rendering, camera is not moved for ui
	ui.draw(window);
	window.display();
}

void Screen::handleEvents() {
    while (const std::optional event = window.pollEvent()) {
        if (onEventFirst(*event)) continue;
        if (handleSystemEvent(*event)) continue;
        if (ui.handleEvent(*event)) continue;
        onEvent(*event);
    }
}

bool Screen::handleSystemEvent(const sf::Event& event) {
	if (event.is<sf::Event::Closed>()) {
		window.close();
		screenState = ScreenState::Closed;
		return true;
	}
	if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
		if (key->code == sf::Keyboard::Key::P) {
			ui.toggleDebug();
			return true;
		}
	}
	if (const auto* rs = event.getIf<sf::Event::Resized>()) {
		window.setView(sf::View(sf::FloatRect({ 0.f, 0.f }, sf::Vector2f(rs->size))));
		ui.resize(static_cast<float>(rs->size.x), static_cast<float>(rs->size.y));
	}
	return false;
}

void Screen::reset() {
	ui.closeAll();
}

void Screen::open() {
	screenState = ScreenState::Open;
	clock.restart();
	while (screenState == ScreenState::Open && window.isOpen()) {
		handleEvents();
		update();
		render();
	}
	reset();
}