#include "stdafx.h"
#include "equipment/Bow.h"

	Bow::Bow(Vector2f playerPosition, FloatRect playerBounds, TileMap* p_sandbox, const vector<vector<Enemy*>*>& p_enemies)
		:m_enemies(p_enemies), m_sandbox(p_sandbox) {
		initTexture();
		initSprite(playerPosition, playerBounds);
		initVariables();
	}

	void Bow::initTexture(){
		if (!m_bowT.loadFromFile("Textures/Weapons/bow1.png")) {
			std::cout << "Error -> Bow -> couldn't load bow texture" << std::endl;
		}
	}
	
	void Bow::initSprite(Vector2f playerPosition, FloatRect playerBounds){
		m_bowS.setTexture(m_bowT);
		m_currentFrame = IntRect(sf::Vector2i(0, 0), sf::Vector2i(36, 74));
		m_bowS.setTextureRect(m_currentFrame);
		m_bowS.setOrigin(sf::Vector2f(18, 37));
		m_bowS.setPosition(sf::Vector2f(playerPosition.x + 27, playerPosition.y + 41));
	}
	
	void Bow::initVariables(){
		m_attackActivation = false;
		m_bowPulled = false;
		m_sideOfAttack = 0;
		m_previousSide = 0;
	}
	
	void Bow::initAnimation(){
		m_animationTimer.restart();
	}
	
	void Bow::update(Vector2f playerPosition, short playerSide, RenderWindow* window, FloatRect viewCords){
		updatePosition(playerPosition, playerSide, window, viewCords);
		updateAnimation();
	}
	
	void Bow::updatePosition(Vector2f playerPosition, short playerSide, RenderWindow* window, FloatRect viewCords){
		Vector2f mouse_pos(Mouse::getPosition(*window));
		if (playerSide == PLAYER_ANIMATION_STATES::MOVING_RIGHT) {
			m_currentFrame.size.x = 36.f;
			if (m_previousSide == 0) {
				m_previousSide = 1;
				m_currentFrame.position.x -= 36.f;
			}
			m_bowS.setTextureRect(m_currentFrame);
			m_bowS.setPosition(sf::Vector2f(playerPosition.x + 27, playerPosition.y + 41));
			m_rotAngle = 180 / 3.14 * std::atan2(mouse_pos.y + (viewCords.position.y - viewCords.size.y / 2) - m_bowS.getPosition().y, mouse_pos.x + (viewCords.position.x - viewCords.size.x / 2) - m_bowS.getPosition().x);
			m_bowS.setRotation(degrees(m_rotAngle));
		}
		else {
			if (m_previousSide == 1) {
				m_previousSide = 0;
				m_currentFrame.position.x += 36.f;
			}
			m_currentFrame.size.x = -36.f;
			m_bowS.setTextureRect(m_currentFrame);
			//21-82
			m_bowS.setPosition(sf::Vector2f(playerPosition.x + 21, playerPosition.y + 41));
			m_rotAngle =180 / 3.14 * std::atan2(mouse_pos.y + (viewCords.position.y - viewCords.size.y / 2) - m_bowS.getPosition().y, mouse_pos.x + (viewCords.position.x - viewCords.size.x / 2) - m_bowS.getPosition().x);
			m_bowS.setRotation(degrees(180 + m_rotAngle));
		}
		if (!m_arrows.empty() && !m_arrows[m_arrows.size() - 1]->isFlying()) {
			m_arrows[m_arrows.size() - 1]->setPosition(m_bowS.getPosition());
			m_arrows[m_arrows.size() - 1]->setRotationAngle(m_rotAngle);
		}
	}

	void Bow::updateArrowPosition(){

	}
	
	void Bow::updateAnimation(){
		//if (m_attackActivation) {
		if (m_sideOfAttack == PLAYER_ANIMATION_STATES::MOVING_RIGHT) {
			if (m_animationTimer.getElapsedTime().asSeconds() >= 0.1f) {
				if (!m_bowPulled && Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
					m_currentFrame.position.y = 0;
					if (m_currentFrame.position.x == 0) {
						m_arrows.push_back(new Arrow(m_bowS.getPosition(), m_sideOfAttack, m_sandbox, m_enemies));
					}
					m_currentFrame.position.x += 36;
					if (m_currentFrame.position.x == 144) {
						m_bowPulled = true;
						//m_arrows.push_back(new Arrow(m_bowS.getPosition(), m_sandbox));
					}
					m_currentFrame.size.x = 36;
					m_animationTimer.restart();
					m_bowS.setTextureRect(m_currentFrame);
				}
			}
		}
		else if (m_sideOfAttack == PLAYER_ANIMATION_STATES::MOVING_LEFT) {
			if (m_animationTimer.getElapsedTime().asSeconds() >= 0.1f) {
				if (!m_bowPulled && Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
					m_currentFrame.position.y = 0;
					
					if (m_currentFrame.position.x == 36) {
						m_arrows.push_back(new Arrow(m_bowS.getPosition(), m_sideOfAttack, m_sandbox, m_enemies));
					}
					m_currentFrame.position.x += 36;
					if (m_currentFrame.position.x == 180) {
  						m_bowPulled = true;
					}
					m_currentFrame.size.x = -36;
					m_animationTimer.restart();
					m_bowS.setTextureRect(m_currentFrame);
				}
			}
		}
	}
	
	void Bow::updateProjectiles(){
		bool erased = false;
		for (int i = 0; i < m_arrows.size(); i++) {
			erased = false;
			m_arrows[i]->update();
			if (m_arrows[i]->isFlying() && !m_arrows[i]->isStuck()) {
				if (m_arrows[i]->updateHit()) {
					m_arrows.erase(m_arrows.begin() + i);
					erased = true;
				}
				if (!erased) {
					m_arrows[i]->updateCollision();
				}
			}
		}
	}
	
	void Bow::render(RenderTarget& target){
		target.draw(m_bowS);
	}
	
	void Bow::renderProjectiles(RenderTarget& target){
		for (auto& i : m_arrows) {
			i->render(target);
		}
	}
	
	void Bow::attack(short sideAttack, Vector2f mousePos, FloatRect viewCords, bool isBtnPressed){
		this->m_sideOfAttack = sideAttack;
		
		m_arrowDir = Vector2f(mousePos.x + (viewCords.position.x - viewCords.size.x / 2), mousePos.y + (viewCords.position.y - viewCords.size.y / 2));

		
		if (isBtnPressed) {
			if (m_animationTimer.getElapsedTime().asSeconds() >= 0.1f) {
				
				if (m_arrows.size() > 30) {
					delete m_arrows[0];
					m_arrows.erase(m_arrows.begin());
				}
			}
		}
		else {
			m_bowPulled = false;
			if (m_sideOfAttack == PLAYER_ANIMATION_STATES::MOVING_RIGHT) {
				if (m_currentFrame.position.x == 144) {
					m_arrows[m_arrows.size() - 1]->letOff(m_arrowDir);
				}
				else {
					if (m_arrows.size() != 0 && !m_arrows[m_arrows.size() - 1]->isFlying()) {
						delete m_arrows[m_arrows.size() - 1];
						m_arrows.erase(m_arrows.begin() + m_arrows.size() - 1);
					}
				}
				m_currentFrame.position.x = 0;
				m_currentFrame.size.x = 36;
			}
			else {
				if (m_currentFrame.position.x == 180) {
					m_arrows[m_arrows.size() - 1]->letOff(m_arrowDir);
				}
				else {
					if (m_arrows.size() != 0 && !m_arrows[m_arrows.size() - 1]->isFlying()) {
						delete m_arrows[m_arrows.size() - 1];
						m_arrows.erase(m_arrows.begin() + m_arrows.size() - 1);
					}
				}
				m_currentFrame.position.x = 36;
				m_currentFrame.size.x = -36;
			}
			m_bowS.setTextureRect(m_currentFrame);
		}
	}
