#pragma once

using namespace sf;

#include "screens/Screen.h"
#include "ui/new/UIPageBuilder.h"
#include "game/Level.h"

class LobbyScreen : public Screen{
protected:
	void addUICallbacks() override;
public:
	LobbyScreen(RenderWindow& w);

};

