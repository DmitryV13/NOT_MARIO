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
	TileMap* m_sandbox;

	Texture m_arrowT;
	Sprite m_arrowS{ Environment::dummyTexture };

	vector<vector<Enemy*>*> m_enemies;

	short m_side;
	bool m_isFlying;
	bool m_stuck;
	float m_speed;
	Vector2f m_destPos;
	Vector2f m_normS;

	void initTexture();
	void initSprite(Vector2f p_initPos);
	void initVariables();
public:
	Arrow(Vector2f p_initPos, short p_side, TileMap* p_sanbox, const vector<vector<Enemy*>*>& p_enemies);

	void update();
	bool updateCollision();

	void letOff(Vector2f p_destPos);
	void setPosition(Vector2f p_position);
	void setRotationAngle(float p_angle);
	const bool isFlying() const;
	const bool isStuck() const;
	bool updateHit();

	void render(RenderTarget& target);
};

