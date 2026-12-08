#include "stdafx.h"
#include "screens/SettingScreen.h"

SettingScreen::SettingScreen(RenderWindow& w)
	: Screen(w) {
	buildGameScreen(uiManager);
	addUICallbacks();
}

void SettingScreen::addUICallbacks() {
	uiManager.findAs<Button>("return_to_lobby")->onClick([this] { screenState = ScreenState::Closed; });
	uiManager.findAs<Button>("open_menu")->onClick([this] { uiManager.openWindow("menu"); });
	uiManager.findAs<Button>("close")->onClick([this] { uiManager.hideWindow("menu"); });

	uiManager.openWindow("demo");
}