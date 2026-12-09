#pragma once
#include "common/Environment.h"

#include "units/player/enums/PLAYER_ANIMATION_SATES.h"
#include "equipment/Weapon.h"
#include "equipment/Projectile.h"
#include "units/enemies/kusaka.h"
#include "units/enemies/EyeEvil.h"
#include "units/enemies/WolfBoss.h"
#include "units/enemies/RedMutant.h"
#include "units/player/GeneralInfo.h"

using namespace::sf;

class CombatStaff : public Weapon{
private:
	GeneralInfo* m_pInfo;
	TileMap* m_sandbox;

	Texture m_staffT;
	Sprite m_staffS{ Environment::dummyTexture };

	vector<vector<Enemy*>*> m_enemies;

	IntRect m_currentFrame;
	Clock m_animationTimer;

	vector<Projectile*> m_projectiles;


	short m_animationState;
	bool m_animationSwitch;
	bool m_attackActivation;
	short m_sideOfAttack;
	short m_previousSide;

	void initTexture();
	void initSprite(Vector2f playerPosition, FloatRect playerBounds);
	void initVariables();
	void initAnimation();

public:
	CombatStaff(Vector2f playerPosition, FloatRect playerBounds, TileMap* p_sandbox,
		const vector<vector<Enemy*>*>& p_enemies, GeneralInfo* p_pInfo);

	void update(Vector2f playerPosition, short playerSide, RenderWindow* window, FloatRect viewCords) override;
	void updatePosition(Vector2f playerPosition, short playerSide, RenderWindow* window, FloatRect viewCords);
	void updateAnimation();
	void updateProjectiles();

	void render(RenderTarget& target) override;
	void renderProjectiles(RenderTarget& target) override;

	void attack(short sideAttack, Vector2f mousePos, FloatRect viewCords, bool isBtnPressed) override;
};

