#pragma once

using namespace::sf;

class Weapon{
public:
	virtual void update(Vector2f playerPosition, short playerSide, RenderWindow* window, FloatRect viewCords);
	virtual void updateProjectiles();

	virtual void render(RenderTarget& target);
	virtual void renderProjectiles(RenderTarget& target);

	virtual void attack(short sideAttack, Vector2f mousePos, FloatRect viewCord, bool isBtnPressed);
};

