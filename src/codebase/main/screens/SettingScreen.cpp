#include "stdafx.h"
#include "screens/SettingScreen.h"

SettingScreen::SettingScreen(RenderWindow& w)
	: Screen(w) {
	buildGameScreen(ui);
	addUICallbacks();
}

void SettingScreen::addUICallbacks() {
	ui.findAs<GButton>("return_to_lobby")->onClick([this] { screenState = ScreenState::Closed; });
	ui.findAs<GButton>("open_menu")->onClick([this] { ui.openWindow("menu"); });
	ui.findAs<GButton>("close")->onClick([this] { ui.hideWindow("menu"); });

	ui.openWindow("demo");
}