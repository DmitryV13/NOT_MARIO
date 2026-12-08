#pragma once

using namespace sf;

#include "screens/Screen.h"
#include "ui/UIPageBuilder.h"
#include "game/GameLevel.h"
#include "game/GameLevelFactory.h"

class GameScreen : public Screen {
protected:
	GameLevel* level = nullptr;

	void addUICallbacks() override;

	bool onEventFirst(const sf::Event& event) override;
	bool onEvent(const sf::Event& event) override;
public:
	GameScreen(RenderWindow& w);

	void update() override;
	void render() override;

	void createGameLevel();
};