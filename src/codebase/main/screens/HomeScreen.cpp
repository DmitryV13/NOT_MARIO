#include "stdafx.h"
#include "screens/HomeScreen.h"

HomeScreen::HomeScreen(RenderWindow& w) 
	: Screen(w) {

	road_map_screen = new LobbyScreen(window);
	setting_screen = new SettingScreen(window);

	buildHomeScreen(uiManager);
	addUICallbacks();
}

void HomeScreen::addUICallbacks() {
	uiManager.findAs<Button>("menu1_b")->onHover([this] {
		uiManager.findAs<ui::Image>("menu1_img")->visible(true);
		uiManager.findAs<ui::Image>("menu2_img")->visible(false);
		uiManager.findAs<ui::Image>("menu3_img")->visible(false);
		});
	uiManager.findAs<Button>("menu2_b")->onHover([this] {
		uiManager.findAs<ui::Image>("menu1_img")->visible(false);
		uiManager.findAs<ui::Image>("menu2_img")->visible(true);
		uiManager.findAs<ui::Image>("menu3_img")->visible(false);
		});
	uiManager.findAs<Button>("menu3_b")->onHover([this] {
		uiManager.findAs<ui::Image>("menu1_img")->visible(false);
		uiManager.findAs<ui::Image>("menu2_img")->visible(false);
		uiManager.findAs<ui::Image>("menu3_img")->visible(true);
		});

	uiManager.findAs<Button>("menu1_b")->onClick([this] { road_map_screen->open(); });
	uiManager.findAs<Button>("menu2_b")->onClick([this] { setting_screen->open(); });
	uiManager.findAs<Button>("menu3_b")->onClick([this] { window.close(); });
}

bool HomeScreen::onEventFirst(const sf::Event& event) {
	//for debugging - ui tree
	//ui.root().dump(std::cout);
	return false;
}