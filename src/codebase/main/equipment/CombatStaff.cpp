#include "stdafx.h"
#include "equipment/CombatStaff.h"

    CombatStaff::CombatStaff(Vector2f playerPosition, FloatRect playerBounds, TileMap* p_sandbox,
                             const vector<vector<Enemy*>*>& p_enemies, GeneralInfo* p_pInfo)
        :m_enemies(p_enemies), m_sandbox(p_sandbox), m_pInfo(p_pInfo) {
        initTexture();
        initSprite(playerPosition, playerBounds);
        initVariables();
    }

    void CombatStaff::initTexture(){
        if (!m_staffT.loadFromFile("Textures/Weapons/staff1.png")) {
            std::cout << "Error -> Sword -> couldn't load staff texture" << std::endl;
        }
    }
    
    void CombatStaff::initSprite(Vector2f playerPosition, FloatRect playerBounds){
        m_staffS.setTexture(m_staffT);
        m_currentFrame = IntRect(sf::Vector2i(0, 0), sf::Vector2i(18, 71));
        m_staffS.setTextureRect(m_currentFrame);
        m_staffS.setOrigin(sf::Vector2f(6, 42));
        m_staffS.setPosition(sf::Vector2f(playerPosition.x + 21, playerPosition.y + 43));
    }
    
    void CombatStaff::initVariables(){
        m_attackActivation = false;
        m_sideOfAttack = 0;
        m_previousSide = 0;
    }
    
    void CombatStaff::initAnimation(){
        m_animationTimer.restart();
    }
    
    void CombatStaff::render(RenderTarget& target){
        target.draw(m_staffS);
    }

    void CombatStaff::renderProjectiles(RenderTarget& target){
        for (auto& i : m_projectiles) {
            i->render(target);
        }
    }
    
    void CombatStaff::update(Vector2f playerPosition, short playerSide, RenderWindow* window, FloatRect viewCords){
        updatePosition(playerPosition, playerSide, window, viewCords);
        updateAnimation();
    }

    void CombatStaff::updatePosition(Vector2f playerPosition, short playerSide, RenderWindow* window, FloatRect viewCords){
        if (playerSide == PLAYER_ANIMATION_STATES::MOVING_RIGHT) {
            m_currentFrame.size.x = 18.f;
            if (m_previousSide == 0) {
                m_previousSide = 1;
                m_currentFrame.position.x = 0.f;
            }
            m_staffS.setOrigin(sf::Vector2f(6, 42));
            m_staffS.setTextureRect(m_currentFrame);
            m_staffS.setPosition(sf::Vector2f(playerPosition.x + 21, playerPosition.y + 43));
        }
        else {
            if (m_previousSide == 1) {
                m_previousSide = 0;
                m_currentFrame.position.x = 18.f;
            }
            m_currentFrame.size.x = -18.f;
            m_staffS.setOrigin(sf::Vector2f(12, 42));
            m_staffS.setTextureRect(m_currentFrame);
            //21-82
            m_staffS.setPosition(sf::Vector2f(playerPosition.x + 27, playerPosition.y + 43));
        }
    }
    
    void CombatStaff::updateAnimation(){
        if (m_attackActivation) {
            if (m_sideOfAttack == PLAYER_ANIMATION_STATES::MOVING_RIGHT) {
                if (m_animationTimer.getElapsedTime().asSeconds() >= 0.04f) {
                    m_currentFrame.position.y = 0;
                    m_currentFrame.position.x += 18;

                    if (m_currentFrame.position.x >= 72.f) {
                        m_currentFrame.position.x = 0.f;
                        m_attackActivation = false;
                    }
                    m_currentFrame.size.x = 18;
                    m_animationTimer.restart();
                    m_staffS.setTextureRect(m_currentFrame);
                }
            }
            else if (m_sideOfAttack == PLAYER_ANIMATION_STATES::MOVING_LEFT) {
                if (m_animationTimer.getElapsedTime().asSeconds() >= 0.04f) {
                    m_currentFrame.position.y = 0;
                    m_currentFrame.position.x += 18;
                    if (m_currentFrame.position.x >= 90.f) {
                        m_currentFrame.position.x = 18.f;
                        m_attackActivation = false;
                    }
                    m_currentFrame.size.x = -18;
                    m_animationTimer.restart();
                    m_staffS.setTextureRect(m_currentFrame);
                }
            }
        }
    }

    void CombatStaff::updateProjectiles(){
        bool erased = false;
        for (int i = 0; i < m_projectiles.size(); i++) {
            m_projectiles[i]->update();
            erased = false;
            if (m_projectiles[i]->updateHit()) {
                m_projectiles.erase(m_projectiles.begin() + i);
                    erased = true;
            }
            if (!erased) {
                if (m_projectiles[i]->updateCollision()) {
                    delete* (m_projectiles.begin() + i);
                    m_projectiles.erase(m_projectiles.begin() + i);
                }
            }
        }
    }
    
    void CombatStaff::attack(short sideAttack, Vector2f mousePos, FloatRect viewCords, bool isBtnPressed){
        if (isBtnPressed) {
            this->m_sideOfAttack = sideAttack;
            m_attackActivation = true;
            if (m_animationTimer.getElapsedTime().asSeconds() >= 0.04f) {
                if (m_projectiles.size() > 30) {
                    delete m_projectiles[0];
                    m_projectiles.erase(m_projectiles.begin());
                }
                if (m_pInfo->changeMana(-8)) {
                    m_projectiles.push_back(new Projectile(m_staffS.getPosition()
                        , Vector2f(mousePos.x + (viewCords.position.x - viewCords.size.x / 2)
                            , mousePos.y + (viewCords.position.y - viewCords.size.y / 2)), m_sandbox
                        , m_enemies));
                    m_pInfo->setManaUtilisation(true);
                }
            }
        }
        else {
            m_pInfo->setManaUtilisation(false);
        }
    }
    