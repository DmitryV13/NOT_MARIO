#include "stdafx.h"
#include "screens/GameScreen.h"

GameScreen::GameScreen(RenderWindow& w)
	: Screen(w) {
	buildGameScreen(ui);
	addUICallbacks();
}

void GameScreen::createGameLevel() {
	delete level;
	level = nullptr;
	level = GameLevelFactory::create(&window);
}

void GameScreen::addUICallbacks() {
	ui.findAs<GButton>("return_to_lobby")->onClick([this] { screenState = ScreenState::Closed; });
	ui.findAs<GButton>("open_menu")->onClick([this] { ui.openWindow("menu"); });
	ui.findAs<GButton>("close")->onClick([this] { ui.hideWindow("menu"); });
}

// temporary solution
bool GameScreen::onEventFirst(const sf::Event& event) {
	if (event.is<sf::Event::KeyReleased>())
		level->handleEvent(event);
	return false;
}

bool GameScreen::onEvent(const sf::Event& event) {
	if (event.is<sf::Event::KeyReleased>()) return false;
	return level->handleEvent(event);
}

void GameScreen::update() {
	sf::View uiView = sf::View(sf::FloatRect({ 0.f, 0.f },
		{ (float)Environment::getScreenWidth(), (float)Environment::getScreenHeight() }));


	float dt = clock.restart().asSeconds();
	level->start();

	window.setView(uiView);
	ui.update(dt);
}

void GameScreen::render() {
	sf::View uiView = sf::View(sf::FloatRect({ 0.f, 0.f },
		{ (float)Environment::getScreenWidth(), (float)Environment::getScreenHeight() }));


	window.clear();
	// window->setView(gameView);
	// game rendering
	level->render();

	window.setView(uiView);
	// ui rendering, camera is not moved for ui
	ui.draw(window);
	window.display();
}