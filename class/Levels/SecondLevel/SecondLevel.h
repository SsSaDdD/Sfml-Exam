#pragma once
#include <SFML/Graphics.hpp>
#include <map>
#include <string>
#include <vector>
#include "../../Tanks/TankPlayer/TankPlayer.h"
#include "../../Tanks/TankEnemy/TankEnemy.h"
#include "../../Bullet/Bullet.h"
#include "../../Potions/Potion.h"
#include "../LevelState.h"

class SecondLevel {
public:
    SecondLevel(float width, float height);
    void update(float dt);
    void draw(sf::RenderWindow& window);

    LevelState getState() const { return m_currentState; }

private:
    struct Wall {
        Wall(const sf::Texture& texture)
            : sprite(texture),
              isDestroyable(false),
              isDead(false),
              isWeak(false)
        {}

        sf::Sprite sprite;
        sf::FloatRect hitbox;
        bool isDestroyable;
        bool isWeak;
        bool isDead = false;
    };

    std::map<char, sf::Texture> textures;
    std::vector<std::string> map;

    std::vector<Wall> m_walls;
    std::vector<sf::RectangleShape> backgroundTiles;

    sf::Text controlsText;
    sf::Font font;

    float tileSize = 40.f;
    sf::Vector2f offset;

    sf::Texture tankTexture;
    std::unique_ptr<TankPlayer> playerTank;
    sf::Texture tankEnemyTexture;
    std::vector<std::unique_ptr<TankEnemy>> enemies;

    sf::Texture m_bulletTexture;
    std::vector<std::unique_ptr<Bullet>> m_bullets;

    LevelState m_currentState;
    sf::Text m_victoryText;
    sf::Text m_defeatText;
    sf::Text m_exitPromptText;

    sf::Texture m_potionShieldTexture;
    sf::Texture m_potionSuperTexture;
    std::vector<std::unique_ptr<Potion>> m_potions;

    sf::RectangleShape m_uiBackground;
    sf::Text m_uiShieldText;
    sf::Text m_uiSuperBulletText;
};