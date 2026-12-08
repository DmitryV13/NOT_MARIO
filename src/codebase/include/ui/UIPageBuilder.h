#pragma once

using namespace sf;


#include "ui/UIManager.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/Image.h"
#include "ui/widgets/TextField.h"
#include "ui/widgets/Checkbox.h"
#include "ui/widgets/Slider.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/Separator.h"
#include "ui/widgets/Bar.h"
#include "ui/widgets/Gallery.h"
#include "common/Environment.h"
#include "common/FontManager.h"
#include "common/TextureManager.h"

using namespace ui;
using ui::Image;

void buildTestScreen(UIManager& m);
void buildLobbyScreen(UIManager& m);
void buildHomeScreen(UIManager& m);
void buildGameScreen(UIManager& m);
