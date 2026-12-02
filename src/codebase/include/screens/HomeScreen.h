#pragma once

using namespace sf;

#include "common/Environment.h"
#include "screens/RoadMap.h"
#include "screens/Setting.h"
#include "ui/new/UIPageBuilder.h"

class HomeScreen {
private:
	double screen_width;
	double screen_height;
	short state;

	TextureManager* t_manager;
	RoadMap* road_map_screen;
	Setting* setting_screen;

	View view;
	RenderWindow& window;
	UIManager ui;
	sf::Clock clock;

	void addUICallbacks();
public:
	HomeScreen(RenderWindow& window, double screen_w, double screen_h);
	HomeScreen();

	void update();
	void render();
	void handleEvents();

	void open();
};