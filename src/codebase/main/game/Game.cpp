#include "stdafx.h"
#include "game/Game.h"

	Game::Game(){
		initResources();
		initWindow();
		initRootScreen();
	}

	void Game::initResources() {
		GTextureManager::initialize("Textures");
		FontManager::initialize("Fonts");
	}

	void Game::initWindow(){
		VideoMode desktop = VideoMode::getDesktopMode();
		Environment::setScreenSize(desktop.size.x, desktop.size.y);
		std::cout << "Window size: " << desktop.size.x << "x" << desktop.size.y << '\n';
		std::cout << "-----------------" << '\n';

		sf::View view = View(sf::FloatRect(
			{ 0.f, 0.f },
			{ static_cast<float>(Environment::getScreenWidth()), static_cast<float>(Environment::getScreenHeight()) }
		));

		window.create(
			sf::VideoMode::getDesktopMode(),
			"NOT_MARIO",
			sf::State::Windowed
		);

		window.setView(view);
		window.setFramerateLimit(144);
	}

	void Game::initRootScreen() {
		home = new HomeScreen(window, Environment::getScreenWidth(), Environment::getScreenHeight());
	}

	void Game::start(){
		home->open();
	}
