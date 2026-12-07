#pragma once

using namespace sf;

#include "screens/Screen.h"
#include "ui/new/UIPageBuilder.h"
#include "game/Level.h"
#include "screens/GameScreen.h"
#include "game/GameLevelFactory.h"

class LobbyScreen : public Screen{
protected:
	GameScreen* game_screen;

	void addUICallbacks() override;
public:
	LobbyScreen(RenderWindow& w);

};

