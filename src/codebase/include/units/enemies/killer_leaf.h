#pragma once
#include "common/Environment.h"

#include "map/Map.h"
#include "map/TileMap.h"
#include "units/player/GeneralInfo.h"

using sf::Sprite;
using sf::RenderWindow;
using sf::FloatRect;
using sf::View;
using sf::Texture;
using sf::IntRect;
using sf::Clock;
using sf::Vector2f;
class killer_leaf
{

protected:
	TileMap* sandbox;
	short attack;
	Texture leaf_T;
	Sprite leaf_S{ Environment::dummyTexture };
	IntRect current_frame;
	Clock animation_timer;
	bool animation_switch;
	GeneralInfo* player_info;
	vector<float> flight_cord_;
	float moveX;
	float moveY;
	sf::Vector2f displacement;
	bool extermination_flag;



	void init_texture();
	void init_sprite();
	void init_animation();

public:
	explicit killer_leaf(TileMap& map, vector<float>flightCord
	, GeneralInfo* player_info_);
	~killer_leaf() = default;

	sf::Vector2f get_position() const;
	const FloatRect get_global_bounds() const;
	void set_position(const float x, const float y);
	void render(sf::RenderTarget& target);
	void update();
	void update_animation();
	void reset_animation_timer();
	bool update_collision_x();
	bool update_collision_y();
	void damage();
	void calculation_formula();
	bool leaf_existence();
};

