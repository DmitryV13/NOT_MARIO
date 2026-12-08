#pragma once

using namespace sf;

#include "screens/Screen.h"
#include "ui/UIPageBuilder.h"

class SettingScreen : public Screen {
protected:
	void addUICallbacks() override;
public:
	SettingScreen(RenderWindow& w);

};

