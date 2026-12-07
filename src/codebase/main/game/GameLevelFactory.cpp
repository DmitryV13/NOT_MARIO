#include "stdafx.h"
#include "game/GameLevelFactory.h"

Level* GameLevelFactory::create(RenderWindow* window, int level, int regime) {
    return new Level(window, level, regime);
}

Level* GameLevelFactory::create(RenderWindow* window) {
    return create(window, getLevel(), getRegime());
}

void GameLevelFactory::setLevel(int l) {
    level = l;
}

void GameLevelFactory::setRegime(int r) {
    regime = r;
}

int GameLevelFactory::getLevel() {
    return level;
}

int GameLevelFactory::getRegime() {
    return regime;
}