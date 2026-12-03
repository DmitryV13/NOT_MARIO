#include "stdafx.h"
#include "screens/HomeScreen.h"

HomeScreen::HomeScreen(RenderWindow& w) 
	: Screen(w) {

	road_map_screen = new LobbyScreen(window);
	setting_screen = new Setting(window);

	buildHomeScreen(ui);
	addUICallbacks();
}

void HomeScreen::addUICallbacks() {
	ui.findAs<GButton>("menu1_b")->onHover([this] {
		ui.findAs<GImage>("menu1_img")->visible(true);
		ui.findAs<GImage>("menu2_img")->visible(false);
		ui.findAs<GImage>("menu3_img")->visible(false);
		});
	ui.findAs<GButton>("menu2_b")->onHover([this] {
		ui.findAs<GImage>("menu1_img")->visible(false);
		ui.findAs<GImage>("menu2_img")->visible(true);
		ui.findAs<GImage>("menu3_img")->visible(false);
		});
	ui.findAs<GButton>("menu3_b")->onHover([this] {
		ui.findAs<GImage>("menu1_img")->visible(false);
		ui.findAs<GImage>("menu2_img")->visible(false);
		ui.findAs<GImage>("menu3_img")->visible(true);
		});

	ui.findAs<GButton>("menu1_b")->onClick([this] { road_map_screen->open(); });
	ui.findAs<GButton>("menu2_b")->onClick([this] { setting_screen->enter(&window); });
	ui.findAs<GButton>("menu3_b")->onClick([this] { window.close(); });
}

bool HomeScreen::onEventFirst(const sf::Event& event) {
	//for debugging - ui tree
	//ui.root().dump(std::cout);
	return false;
}