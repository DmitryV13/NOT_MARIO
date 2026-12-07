#pragma once

using namespace sf;

#include "screens/Screen.h"
#include "ui/new/UIPageBuilder.h"
#include "game/Level.h"

class GameScreen : public Screen {
protected:
	Level* level;

	void addUICallbacks() override;
public:
	GameScreen(RenderWindow& w);

	void update() override;
	void render() override;
};