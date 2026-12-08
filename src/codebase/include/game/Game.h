#pragma once

using namespace sf;

#include "common/Environment.h"
#include "screens/HomeScreen.h"

class Game{
private:
	RenderWindow window;
	HomeScreen* home;

	void initResources();
	void initWindow();
	void initRootScreen();

public:
	Game();

	void start();
};

