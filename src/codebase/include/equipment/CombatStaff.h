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
	GeneralInfo* p_info;
	TileMap* sandbox;

	Texture staff_T;
	Sprite staff_S{ Environment::dummyTexture };

	vector<vector<Enemy*>*> enemies;

	IntRect currentFrame;
	Clock animationTimer;

	vector<Projectile*> projectiles;


	short animationState;
	bool animationSwitch;
	bool attack_activation;
	short side_of_attack;
	short previous_side;

	void initTexture();
	void initSprite(Vector2f player_position, FloatRect player_bounds);
	void initVariables();
	void initAnimation();

public:
	CombatStaff(Vector2f player_position, FloatRect player_bounds, TileMap* sandbox_,
		const vector<vector<Enemy*>*>& enemies_, GeneralInfo* p_info_);

	void update(Vector2f player_position, short player_side, RenderWindow* window, FloatRect view_cords) override;
	void updatePosition(Vector2f player_position, short player_side, RenderWindow* window, FloatRect view_cords);
	void updateAnimation();
	void updateProjectiles();

	void render(RenderTarget& target) override;
	void renderProjectiles(RenderTarget& target) override;

	void attack(short side_attack, Vector2f mouse_pos, FloatRect view_cords, bool is_btn_pressed) override;
};

