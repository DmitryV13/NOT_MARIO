#pragma once
#include "common/Environment.h"
#include "units/player/enums/PLAYER_ANIMATION_SATES.h"
#include "equipment/Weapon.h"
#include "units/enemies/kusaka.h"
#include "units/enemies/EyeEvil.h"
#include "units/enemies/WolfBoss.h"
#include "units/enemies/RedMutant.h"


using namespace::sf;

class Sword : public Weapon{
private:
	Texture m_swordT;
	Sprite m_swordS{ Environment::dummyTexture };
	
	vector<vector<Enemy*>*> m_enemies;

	IntRect m_currentFrame;
	Clock m_animationTimer;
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
	Sword(Vector2f playerPosition, FloatRect playerBounds, const vector<vector<Enemy*>*>& p_enemies);

	void update(Vector2f playerPosition, short playerSide, RenderWindow* window, FloatRect viewCords) override;
	void updatePosition(Vector2f playerPosition, short playerSide, RenderWindow* window, FloatRect viewCords);
	void updateAnimation();

	void render(RenderTarget& target) override;

	void attack(short sideAttack, Vector2f mousePos, FloatRect viewCord, bool isBtnPressed) override;
};