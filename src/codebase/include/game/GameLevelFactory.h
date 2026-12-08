#pragma once

using namespace sf;

#include "game/GameLevel.h"

class GameLevelFactory {
private:
    inline static int level = 1;
    inline static int regime = 0;

public:
    static void setLevel(int l);
    static void setRegime(int r);

    static int getLevel();
    static int getRegime();

    static GameLevel* create(RenderWindow* window, int level, int regime);
    static GameLevel* create(RenderWindow* window);
};