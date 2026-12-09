#pragma once
#include "common/Environment.h"

#include "units/player/enums/PLAYER_ANIMATION_SATES.h"
#include "equipment/Weapon.h"
#include "equipment/Arrow.h"
#include "map/TileMap.h"
#include "units/enemies/kusaka.h"
#include "units/enemies/EyeEvil.h"
#include "units/enemies/WolfBoss.h"
#include "units/enemies/RedMutant.h"

using namespace::sf;

class Bow : public Weapon{
private:
	TileMap* m_sandbox;

	Texture m_bowT;
	Sprite m_bowS{ Environment::dummyTexture };

	vector<vector<Enemy*>*> m_enemies;

	IntRect m_currentFrame;
	Clock m_animationTimer;

	vector<Arrow*> m_arrows;
	Vector2f m_arrowDir;


	bool m_bowPulled;
	float m_rotAngle;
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
	Bow(Vector2f playerPosition, FloatRect playerBounds, TileMap* p_sandbox, const vector<vector<Enemy*>*>& p_enemies);

	void update(Vector2f playerPosition, short playerSide, RenderWindow* window, FloatRect viewCords) override;
	void updatePosition(Vector2f playerPosition, short playerSide, RenderWindow* window, FloatRect viewCords);
	void updateArrowPosition();
	void updateAnimation();
	void updateProjectiles();

	void render(RenderTarget& target) override;
	void renderProjectiles(RenderTarget& target) override;

	void attack(short sideAttack, Vector2f mousePos, FloatRect viewCords, bool isBtnPressed) override;
};

