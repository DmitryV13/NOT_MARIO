#pragma once
#include "common/Environment.h"

#include "units/player/enums/PLAYER_ANIMATION_SATES.h"
#include "map/TileMap.h"
#include "units/enemies/kusaka.h"
#include "units/enemies/EyeEvil.h"
#include "units/enemies/WolfBoss.h"
#include "units/enemies/RedMutant.h"

using namespace::sf;

class Arrow{
private:
	TileMap* sandbox;

	Texture arrow_T;
	Sprite arrow_S{ Environment::dummyTexture };

	vector<vector<Enemy*>*> enemies;

	short side;
	bool is_flying;
	bool stuck;
	float speed;
	Vector2f dest_pos;
	Vector2f norm_s;

	void initTexture();
	void initSprite(Vector2f init_pos);
	void initVariables();
public:
	Arrow(Vector2f init_pos, short side, TileMap* sanbox_, const vector<vector<Enemy*>*>& enemies_);

	void update();
	bool updateCollision();

	void letOff(Vector2f dest_pos_);
	void setPosition(Vector2f position);
	void setRotationAngle(float angle);
	const bool isFlying() const;
	const bool isStuck() const;
	bool updateHit();

	void render(RenderTarget& target);
};

