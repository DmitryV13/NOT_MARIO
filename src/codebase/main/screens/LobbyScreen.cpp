#include "stdafx.h"
#include "screens/LobbyScreen.h"

LobbyScreen::LobbyScreen(RenderWindow& w)
	: Screen(w) {

	game_screen = new GameScreen(window);

	buildLobbyScreen(uiManager);
	addUICallbacks();
}

void LobbyScreen::addUICallbacks() {
	uiManager.findAs<Button>("back_b")->onClick([this] { screenState = ScreenState::Closed; });

	uiManager.findAs<Button>("next_b")->onClick([this] { uiManager.findAs<Gallery>("gal")->nextImg(); });
	uiManager.findAs<Button>("previous_b")->onClick([this] { uiManager.findAs<Gallery>("gal")->previousImg(); });
	uiManager.findAs<Button>("play_b")->onClick([this] { uiManager.openWindow("levels"); });
	uiManager.findAs<Button>("levels_close_b")->onClick([this] { uiManager.hideWindow("levels"); });

	uiManager.findAs<Button>("static_level_button1")->onClick([this] {
		//Level* level;
		//level = new Level(&window, 4, 1);
		//level->start();
		//delete level;
		GameLevelFactory::setLevel(4);
		GameLevelFactory::setRegime(1);
		game_screen->createGameLevel();
		game_screen->open();
		});

	uiManager.findAs<Button>("static_level_button2")->onClick([this] {
		GameLevelFactory::setLevel(5);
		GameLevelFactory::setRegime(1);
		//Level* level;
		//level = new Level(&window, 5, 1);
		//level->start();
		//delete level;
		game_screen->createGameLevel();
		game_screen->open();
		});

	uiManager.findAs<Button>("infinite_level_button1")->onClick([this] {
		//Level* level;
		//level = new Level(&window, 1, -1);
		//level->start();
		//delete level;
		GameLevelFactory::setLevel(1);
		GameLevelFactory::setRegime(-1);
		game_screen->createGameLevel();
		game_screen->open();
		});

	uiManager.findAs<Button>("infinite_level_button2")->onClick([this] {
		//Level* level;
		//level = new Level(&window, 2, -1);
		//level->start();
		//delete level;
		GameLevelFactory::setLevel(2);
		GameLevelFactory::setRegime(-1);
		game_screen->createGameLevel();
		game_screen->open();
		});

	uiManager.findAs<Button>("infinite_level_button3")->onClick([this] {
		//Level* level;
		//level = new Level(&window, 3, -1);
		//level->start();
		//delete level;
		GameLevelFactory::setLevel(3);
		GameLevelFactory::setRegime(-1);
		game_screen->createGameLevel();
		game_screen->open();
		});
}