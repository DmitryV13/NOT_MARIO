#pragma once

using namespace sf;

#include "ui/new/UIManager.h"
#include "ui/new/GButton.h"
#include "ui/new/GImage.h"
#include "ui/new/GTextField.h"
#include "ui/new/GCheckbox.h"
#include "ui/new/GSlider.h"
#include "ui/new/GLabel.h"
#include "ui/new/GSeparator.h"
#include "ui/new/GBar.h"
#include "ui/custom/Gallery.h"
#include "common/Environment.h"
#include "common/FontManager.h"
#include "common/GTextureManager.h"

void buildTestScreen(UIManager& ui);
void buildLobbyScreen(UIManager& ui);
void buildHomeScreen(UIManager& ui);
void buildGameScreen(UIManager& ui);
