#pragma once

using namespace::sf;

#include "units/enemies/BushKiller.h"
#include "game/enums/GAME_STATE.h"
#include "units/player/Player.h"
#include "map/TileMap.h"
#include "screens/MyView.h"
#include "units/enemies/EyeEvil.h"
#include "units/enemies/kusaka.h"
#include "units/enemies/RedMutant.h"
#include "units/enemies/WolfBoss.h"
#include "units/enemies/Enemy.h"
#include "units/enemies/hornet.h"
#include "units/enemies/HornetHive.h"
#include "map/enums/OBJECT_TYPE.h"

class GameLevel {
private:
	RenderWindow* window;

	Clock menu_timer;

	Object* available_object;

	Player* player;
	TileMap sandbox;
	MyView myView;
	View gameView;
	//Cursor* cursor;

	vector<BushKiller*>* bush_killers_vector;
	vector<EyeEvil*>* evil_ball_vector;
	vector<kusaka*>* Kusaka_vector;
	vector<RedMutant*>* Red_Mutant_vector_;
	vector<WolfBoss*>* boss_vector;
	vector<hornet*>* hornet_vector;
	vector<HornetHive*>* hornet_hives_vector;

	short object_available;

	int num_of_enemy_{ 1 };
	short regime;
	double screenWidth;
	double screenHeight;

	short game_state;


	//void initWindow();
	void initPlayer(short level);
	void initView();
	void init_enemy();
	void random_init_enemy();
public:
	GameLevel(RenderWindow* window_, short level, short regime_);
	~GameLevel();

	void finishGame(float q);
	void continueGame(float q);

	//const sf::RenderWindow& getWindow() const;
	void update();
	bool handleEvent(const sf::Event& event);
	void updatePlayer();
	void updateView();

	void update_Enemy();
	void updateMap();
	//void updateLifeBar();
	//void updateObjectsCollision();

	void renderPLayer();
	void renderMap();
	void render();

	void renderEnemy();

	void start();
	void initWeapons();
};

