#include "stdafx.h"
#include "equipment/Arrow.h"

	Arrow::Arrow(Vector2f p_initPos, short p_side,TileMap* p_sanbox, const vector<vector<Enemy*>*>& p_enemies)
		:m_enemies(p_enemies), m_side(p_side), m_speed(10), m_sandbox(p_sanbox){
		initTexture();
		initSprite(p_initPos);
		initVariables();
	}

	void Arrow::initTexture(){
		if (!m_arrowT.loadFromFile("Textures/Weapons/arrow1.png")) {
			std::cout << "Error -> Arrow -> couldn't load arrow texture" << std::endl;
		}
	}
	
	void Arrow::initSprite(Vector2f p_initPos){
		m_arrowS.setTexture(m_arrowT);
		m_arrowS.setTextureRect(IntRect(sf::Vector2i(0, 0), sf::Vector2i(40, 5)));
		m_arrowS.setOrigin(sf::Vector2f(18, 2));
		m_arrowS.setScale(sf::Vector2f(1.2, 1.2));
		m_arrowS.setPosition(sf::Vector2f(p_initPos.x, p_initPos.y));
	}
	
	void Arrow::initVariables(){
		m_isFlying = false;
		m_stuck = false;
	}
	
	void Arrow::update(){
		if (m_isFlying) {
			m_arrowS.move(m_normS * m_speed);
		}
	}

	void Arrow::letOff(Vector2f p_destPos){
		m_destPos = p_destPos;
		Vector2f s = m_destPos - m_arrowS.getPosition();
		m_normS = s / static_cast<float>(sqrt(pow(s.x, 2) + pow(s.y, 2)));
		m_isFlying = true;
	}

	void Arrow::setPosition(Vector2f p_position){
		m_arrowS.setPosition(p_position);
	}

	void Arrow::setRotationAngle(float p_angle){
		m_arrowS.setRotation(degrees(90.f));
	}

	const bool Arrow::isFlying() const{
		return m_isFlying;
	}

	const bool Arrow::isStuck() const{
		return m_stuck;
	}


	bool Arrow::updateHit() {
		for (auto enemy_l : m_enemies)
		{
			for(auto enemy : *enemy_l ){
				if (m_arrowS.getGlobalBounds().findIntersection((enemy)->get_global_bounds())) {
					enemy->changeHP(10);
					return true;
				}
			}
		}

		return false;
	}
	
	bool Arrow::updateCollision(){
		for (int i = (m_arrowS.getPosition().y - 4) / 64; i < (m_arrowS.getPosition().y + 3) / 64; i++) {
			for (int j = (m_arrowS.getPosition().x - 4) / 64; j < (m_arrowS.getPosition().x + 3) / 64; j++) {
				if (m_sandbox->outOfMap(i, j) && m_sandbox->isBlock(i, j)) {
					FloatRect bul = m_arrowS.getGlobalBounds();
					FloatRect til(
						{ static_cast<float>(j * 64), static_cast<float>(i * 64) },
						{ 64.f, 64.f }
					);
					if (bul.findIntersection(til)) {
						m_normS.x = 0;
						m_normS.y = 0;
						m_stuck = true;
						return true;
					}
				}
			}
		}
		return false;
	}
	
	void Arrow::render(RenderTarget& target){
		target.draw(m_arrowS);
	}
	