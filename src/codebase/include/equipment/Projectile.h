#pragma once
#include "common/Environment.h"

#include "map/TileMap.h"
#include "units/enemies/kusaka.h"
#include "units/enemies/EyeEvil.h"
#include "units/enemies/WolfBoss.h"
#include "units/enemies/RedMutant.h"

using namespace::sf;

class Projectile{
private:
	TileMap* m_sandbox;

	Texture m_projectileT;
	Sprite m_projectileS{ Environment::dummyTexture };

	vector<vector<Enemy*>*> m_enemies;

	float m_speed;
	Vector2f m_destPos;
	Vector2f m_normS;

	void initTexture();
	void initSprite(Vector2f initPos);
	void initVariables();
public:
	Projectile(Vector2f initPos, Vector2f destPos, TileMap* p_sandbox, const vector<vector<Enemy*>*>& p_enemies);

	void update();
	bool updateCollision();
	bool updateHit();

	void render(RenderTarget& target);
};

