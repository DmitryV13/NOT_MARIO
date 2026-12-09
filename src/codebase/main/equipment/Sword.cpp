#include "stdafx.h"
#include "equipment/Sword.h"



    Sword::Sword(Vector2f playerPosition, FloatRect playerBounds, const vector<vector<Enemy*>*>& p_enemies)
    :m_enemies(p_enemies) {
        initTexture();
        initSprite(playerPosition, playerBounds);
        initVariables();
    }
    
    void Sword::initTexture() {
        if (!m_swordT.loadFromFile("Textures/Weapons/sword1.png")) {
            std::cout << "Error -> Sword -> couldn't load sword texture" << std::endl;
        }
    }
    
    void Sword::initSprite(Vector2f playerPosition, FloatRect playerBounds) {
        m_swordS.setTexture(m_swordT);
        m_currentFrame = IntRect(sf::Vector2i(0, 0), sf::Vector2i(92, 112));
        m_swordS.setTextureRect(m_currentFrame);
        // 10 64 sword's grip
        // 27 41 hero's hand
        // y= py-(64-41)
        // x= px-(10-27)
        m_swordS.setPosition(sf::Vector2f(playerPosition.x + 17, playerPosition.y - 23));
    }
    
    void Sword::initVariables() {
        m_attackActivation = false;
        m_sideOfAttack = 0;
        m_previousSide = 0;
    }
    
    void Sword::initAnimation() {
        m_animationTimer.restart();
    }
    
    void Sword::render(RenderTarget& target) {
        target.draw(m_swordS);
    }
    
    void Sword::update(Vector2f playerPosition, short playerSide, RenderWindow* window, FloatRect viewCords){
        updatePosition(playerPosition, playerSide, window, viewCords);
        updateAnimation();
    }
    
    void Sword::updatePosition(Vector2f playerPosition, short playerSide, RenderWindow* window, FloatRect viewCords) {
        Vector2f mouse_pos(Mouse::getPosition(*window));
        if (playerSide == PLAYER_ANIMATION_STATES::MOVING_RIGHT) {
            m_currentFrame.size.x = 92.f;
            if (m_previousSide == 0) {
                m_previousSide = 1;
                m_currentFrame.position.x = 0.f;
            }
            m_swordS.setOrigin(sf::Vector2f(10, 64));
            m_swordS.setTextureRect(m_currentFrame);
            m_swordS.setPosition(sf::Vector2f(playerPosition.x + 27, playerPosition.y + 41 ));
            m_swordS.setRotation(degrees(180 / 3.14 * std::atan2(mouse_pos.y + (viewCords.position.y - viewCords.size.y / 2) - m_swordS.getPosition().y, mouse_pos.x + (viewCords.position.x - viewCords.size.x / 2) - m_swordS.getPosition().x)));
        }
        else {
            if (m_previousSide == 1) {
                m_previousSide = 0;
                m_currentFrame.position.x = 92.f;
            }
            m_currentFrame.size.x = -92.f;
            m_swordS.setOrigin(sf::Vector2f(82, 64));
            m_swordS.setTextureRect(m_currentFrame);
            //21-82
            m_swordS.setPosition(sf::Vector2f(playerPosition.x +21, playerPosition.y +41));
            m_swordS.setRotation(degrees(180 + 180 / 3.14 * std::atan2(mouse_pos.y + (viewCords.position.y - viewCords.size.y / 2) - m_swordS.getPosition().y, mouse_pos.x + (viewCords.position.x - viewCords.size.x / 2) - m_swordS.getPosition().x)));
        }
    }
    
    void Sword::updateAnimation() {
        if (m_attackActivation) {
            if (m_sideOfAttack == PLAYER_ANIMATION_STATES::MOVING_RIGHT) {
                if (m_animationTimer.getElapsedTime().asSeconds() >= 0.03f) {
                    m_currentFrame.position.y = 0;
                    m_currentFrame.position.x += 92;
                   
                    if (m_currentFrame.position.x >= 552.f) {
                        m_currentFrame.position.x = 0.f;
                        m_attackActivation = false;
                    }
                    m_currentFrame.size.x = 92;
                    m_animationTimer.restart();
                    m_swordS.setTextureRect(m_currentFrame);
                }
            }
            else if (m_sideOfAttack == PLAYER_ANIMATION_STATES::MOVING_LEFT) {
                if (m_animationTimer.getElapsedTime().asSeconds() >= 0.03f) {
                    m_currentFrame.position.y = 0;
                    m_currentFrame.position.x += 92;
                    if (m_currentFrame.position.x >= 644.f) {
                        m_currentFrame.position.x = 92.f;
                        m_attackActivation = false;
                    }
                    m_currentFrame.size.x = -92;
                    m_animationTimer.restart();
                    m_swordS.setTextureRect(m_currentFrame);
                }
            }
        }
    }
    
    void Sword::attack(short sideAttack, Vector2f mousePos, FloatRect viewCord, bool isBtnPressed) {
        //3 - right
        //2 - left
        if (isBtnPressed) {
            this->m_sideOfAttack = sideAttack;
            m_attackActivation = true;

            for (auto enemy_l : m_enemies)
            {
                for (auto enemy : *enemy_l) {
                    if (m_swordS.getGlobalBounds().findIntersection((enemy)->get_global_bounds()).has_value()) {
                        enemy->changeHP(10);
                    }
                }
            }
        }
    }
    