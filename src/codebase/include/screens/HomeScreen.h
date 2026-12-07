#pragma once

using namespace sf;

#include "screens/LobbyScreen.h"
#include "screens/SettingScreen.h"
#include "screens/Screen.h"
#include "ui/new/UIPageBuilder.h"

class HomeScreen : public Screen {
protected:
	LobbyScreen* road_map_screen;
	SettingScreen* setting_screen;

	void addUICallbacks() override;

	bool onEventFirst(const sf::Event& event) override;
public:
	HomeScreen(RenderWindow& w);
};