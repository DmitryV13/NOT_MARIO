#include "stdafx.h"
#include "equipment/Projectile.h"

	Projectile::Projectile(Vector2f initPos, Vector2f destPos, TileMap* p_sandbox, const vector<vector<Enemy*>*>& p_enemies)
		:m_enemies(p_enemies), m_destPos(destPos), m_speed(10), m_sandbox(p_sandbox) {
		//std::cout << init_pos.x << "  " << init_pos.y << std::endl;
		initTexture();
		initSprite(initPos);
		initVariables();
	}
	
	void Projectile::initTexture(){
		if (!m_projectileT.loadFromFile("Textures/Weapons/projectile1.png")) {
			std::cout << "Error -> Projectile -> couldn't load projectile texture" << std::endl;
		}
	}
	
	void Projectile::initSprite(Vector2f initPos){
		m_projectileS.setTexture(m_projectileT);
		m_projectileS.setTextureRect(IntRect(sf::Vector2i(0, 0), sf::Vector2i(18, 18)));
		m_projectileS.setScale(sf::Vector2f(2, 2));
		m_projectileS.setOrigin(sf::Vector2f(9, 9));
		m_projectileS.setPosition(Vector2f(initPos.x, initPos.y-42+12));
	}

	void Projectile::initVariables(){
		Vector2f s = m_destPos - m_projectileS.getPosition();
		m_normS = s / static_cast<float>(sqrt(pow(s.x, 2) + pow(s.y, 2)));
	}
	
	void Projectile::update(){
		m_projectileS.move(m_normS * m_speed);
	}

	bool Projectile::updateCollision(){
		for (int i = (m_projectileS.getPosition().y-4) / 64; i < (m_projectileS.getPosition().y + 3) / 64; i++) {
			for (int j = (m_projectileS.getPosition().x-4) / 64; j < (m_projectileS.getPosition().x + 3) / 64; j++) {
				if (m_sandbox->outOfMap(i, j) && m_sandbox->isBlock(i, j)) {
					FloatRect bul = m_projectileS.getGlobalBounds();
					FloatRect til(
						{ static_cast<float>(j * 64), static_cast<float>(i * 64) },
						{ 64.f, 64.f }
					);
					if (bul.findIntersection(til).has_value()) {
						return true;
					}
				}
			}
		}
		return false;
	}

	bool Projectile::updateHit(){
		for (auto enemy_l : m_enemies)
		{
			for (auto enemy : *enemy_l) {
				if (m_projectileS.getGlobalBounds().findIntersection((enemy)->get_global_bounds()).has_value()) {
					enemy->changeHP(10);
					return true;
				}
			}
		}
		
		return false;
	}

	
	
	void Projectile::render(RenderTarget& target){
		target.draw(m_projectileS);
	}
	