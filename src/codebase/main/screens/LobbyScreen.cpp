#include "stdafx.h"
#include "screens/LobbyScreen.h"

LobbyScreen::LobbyScreen(RenderWindow& w)
	: Screen(w) {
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
		Level* level;
		level = new Level(&window, 4, 1);
		level->start();
		delete level;
		});

	ui.findAs<GButton>("static_level_button2")->onClick([this] {
		Level* level;
		level = new Level(&window, 5, 1);
		level->start();
		delete level;
		});

	ui.findAs<GButton>("infinite_level_button1")->onClick([this] {
		Level* level;
		level = new Level(&window, 1, -1);
		level->start();
		delete level;
		});

	ui.findAs<GButton>("infinite_level_button2")->onClick([this] {
		Level* level;
		level = new Level(&window, 2, -1);
		level->start();
		delete level;
		});

	ui.findAs<GButton>("infinite_level_button3")->onClick([this] {
		Level* level;
		level = new Level(&window, 3, -1);
		level->start();
		delete level;
		});
}