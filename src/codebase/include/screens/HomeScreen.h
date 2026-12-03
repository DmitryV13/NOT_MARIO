#pragma once

using namespace sf;

#include "screens/LobbyScreen.h"
#include "screens/Setting.h"
#include "screens/Screen.h"
#include "ui/new/UIPageBuilder.h"

class HomeScreen : public Screen {
private:
	TextureManager* t_manager;
	LobbyScreen* road_map_screen;
	Setting* setting_screen;

	void addUICallbacks() override;

	bool onEventFirst(const sf::Event& event) override;
public:
	HomeScreen(RenderWindow& w);
};