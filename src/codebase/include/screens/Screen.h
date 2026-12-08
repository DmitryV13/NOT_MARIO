#pragma once

using namespace sf;

#include "ui/UIManager.h"

using namespace ui;

class Screen {
public:
	enum class ScreenState { Closed, Open };
protected:
	ScreenState screenState = ScreenState::Open;
	RenderWindow& window;
	UIManager uiManager;
	sf::Clock clock;

	virtual void addUICallbacks() = 0;

	// before everything
	virtual bool onEventFirst(const sf::Event& event) { return false; };
	// system events - Closed, Resized
	virtual bool handleSystemEvent(const sf::Event& event);
	// after everything - game page events
	virtual bool onEvent(const sf::Event& event) { return false; };

	virtual void reset();
public:
	virtual ~Screen() = default;
	Screen(RenderWindow& w);

	Screen(const Screen&) = delete;
	Screen& operator=(const Screen&) = delete;

	ScreenState& getScreenState() { return screenState;	}

	virtual void update();
	virtual void render();
	virtual void handleEvents();

	virtual void open();
};