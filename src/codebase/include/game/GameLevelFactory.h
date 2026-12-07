#pragma once

using namespace sf;

#include "game/Level.h"

class GameLevelFactory {
private:
    inline static int level = 1;
    inline static int regime = 0;

public:
    static void setLevel(int l);
    static void setRegime(int r);

    static int getLevel();
    static int getRegime();

    static Level* create(RenderWindow* window, int level, int regime);
    static Level* create(RenderWindow* window);
};