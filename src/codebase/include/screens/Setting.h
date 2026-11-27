#pragma once
#include "screens/MainMenuOption.h"
#include "ui/enums/POP_UP_WINDOW_STATE.h"
#include "screens/enums/PAGE_STATE.h"
#include "ui/new/UIManager.h"
#include "ui/new/GButton.h"
#include "ui/new/GImage.h"
#include "ui/new/GTextField.h"
#include "ui/new/GCheckbox.h"
#include "ui/new/GSlider.h"
#include "ui/new/GLabel.h"
#include "ui/new/GSeparator.h"

using namespace sf;

class Setting : public MainMenuOption {
public:
	RenderWindow* window;
	short state;
	UIManager ui;
	sf::Clock clock;

	Setting(RenderWindow* window_, double screen_w, double screen_h);
	void update();
	void render();
	void handleEvents();

	void enter(RenderWindow* window) override;
};

