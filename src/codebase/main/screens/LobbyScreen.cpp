#include "stdafx.h"
#include "screens/LobbyScreen.h"

LobbyScreen::LobbyScreen(RenderWindow& w)
	: Screen(w) {

	game_screen = new GameScreen(window);

	buildLobbyScreen(ui);
	addUICallbacks();
}

void LobbyScreen::addUICallbacks() {
	ui.findAs<GButton>("back_b")->onClick([this] { screenState = ScreenState::Closed; });

	ui.findAs<GButton>("next_b")->onClick([this] { ui.findAs<Gallery>("gal")->nextImg(); });
	ui.findAs<GButton>("previous_b")->onClick([this] { ui.findAs<Gallery>("gal")->previousImg(); });
	ui.findAs<GButton>("play_b")->onClick([this] { ui.openWindow("levels"); });
	ui.findAs<GButton>("levels_close_b")->onClick([this] { ui.hideWindow("levels"); });

	ui.findAs<GButton>("static_level_button1")->onClick([this] { 
		//Level* level;
		//level = new Level(&window, 4, 1);
		//level->start();
		//delete level;
		GameLevelFactory::setLevel(4);
		GameLevelFactory::setRegime(1);
		game_screen->createGameLevel();
		game_screen->open();
		});

	ui.findAs<GButton>("static_level_button2")->onClick([this] {
		GameLevelFactory::setLevel(5);
		GameLevelFactory::setRegime(1);
		//Level* level;
		//level = new Level(&window, 5, 1);
		//level->start();
		//delete level;
		game_screen->createGameLevel();
		game_screen->open();
		});

	ui.findAs<GButton>("infinite_level_button1")->onClick([this] {
		//Level* level;
		//level = new Level(&window, 1, -1);
		//level->start();
		//delete level;
		GameLevelFactory::setLevel(1);
		GameLevelFactory::setRegime(-1);
		game_screen->createGameLevel();
		game_screen->open();
		});

	ui.findAs<GButton>("infinite_level_button2")->onClick([this] {
		//Level* level;
		//level = new Level(&window, 2, -1);
		//level->start();
		//delete level;
		GameLevelFactory::setLevel(2);
		GameLevelFactory::setRegime(-1);
		game_screen->createGameLevel();
		game_screen->open();
		});

	ui.findAs<GButton>("infinite_level_button3")->onClick([this] {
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