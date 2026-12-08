#include "stdafx.h"
#include "screens/GameScreen.h"

GameScreen::GameScreen(RenderWindow& w)
	: Screen(w) {
	buildGameScreen(uiManager);
	addUICallbacks();
}

void GameScreen::createGameLevel() {
	delete level;
	level = nullptr;
	level = GameLevelFactory::create(&window);
}

void GameScreen::addUICallbacks() {
	uiManager.findAs<Button>("return_to_lobby")->onClick([this] { screenState = ScreenState::Closed; });
	uiManager.findAs<Button>("open_menu")->onClick([this] { uiManager.openWindow("menu"); });
	uiManager.findAs<Button>("close")->onClick([this] { uiManager.hideWindow("menu"); });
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
	uiManager.update(dt);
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
	uiManager.draw(window);
	window.display();
}