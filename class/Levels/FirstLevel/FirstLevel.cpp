#include "FirstLevel.h"
#include "../../Tanks/TankPlayer/TankPlayer.h"
#include "../../Tanks/TankEnemy/TankEnemy.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <string>

FirstLevel::FirstLevel(float width, float height)
    : controlsText(font, "W A S D - Move | SPACE - Shoot", 28),
      m_currentState(LevelState::Playing),
      m_victoryText(font, "", 80),
      m_defeatText(font, "", 80),
      m_exitPromptText(font, "", 30),
      m_uiShieldText(font, "", 16),
      m_uiSuperBulletText(font, "", 16)
{
    if (!font.openFromFile("matherial/rob.ttf")) std::cerr << "Failed to load font: matherial/rob.ttf\n";

    if (!textures['w'].loadFromFile("matherial/wall.png")) std::cerr << "Failed to load wall.png\n";
    if (!textures['s'].loadFromFile("matherial/wallS.png")) std::cerr << "Failed to load wallS.png\n";
    if (!textures['n'].loadFromFile("matherial/notWall.jpg")) std::cerr << "Failed to load notWall.jpg\n";
    if (!tankTexture.loadFromFile("matherial/tankP.png")) std::cerr << "Failed to load tankP.png\n";
    if (!tankEnemyTexture.loadFromFile("matherial/tankE.png")) std::cerr << "Failed to load tankE.png\n";
    if (!m_bulletTexture.loadFromFile("matherial/bullet.png")) std::cerr << "Failed to load bullet.png\n";
    if (!m_potionShieldTexture.loadFromFile("matherial/potionA.png")) std::cerr << "Failed to load potionA.png\n";
    if (!m_potionSuperTexture.loadFromFile("matherial/potionS.png")) std::cerr << "Failed to load potionS.png\n";

    map = {
        "ssssssssssssssssssss",
        "s..................s",
        "s..www....nnn......s",
        "s..................s",
        "s....s.......s.....s",
        "s....s...www.s.....s",
        "s....s.......s.....s",
        "s..nnn.............s",
        "s.........s........s",
        "s....www..s..nnn...s",
        "s.........s........s",
        "s....s.......s.....s",
        "s..................s",
        "s..................s",
        "ssssssssssssssssssss"
    };

    tileSize = 40.f;
    float mapWidth = map[0].size() * tileSize;
    float mapHeight = map.size() * tileSize;
    offset = {
        (width - mapWidth) / 2.f,
        (height - mapHeight) / 2.f - 50.f
    };

    for (int y = 0; y < map.size(); ++y) {
        for (int x = 0; x < map[y].size(); ++x) {
            char symbol = map[y][x];
            sf::Vector2f pos = {offset.x + x * tileSize, offset.y + y * tileSize};

            sf::RectangleShape background({tileSize, tileSize});
            background.setPosition(pos);
            background.setFillColor(sf::Color(10, 10, 10));
            backgroundTiles.push_back(background);

            if (symbol == '.') continue;

            Wall newWall(textures[symbol]);
            auto texSize = textures[symbol].getSize();
            newWall.sprite.setScale({tileSize / texSize.x, tileSize / texSize.y});
            newWall.sprite.setPosition(pos);
            newWall.hitbox = sf::FloatRect(pos, {tileSize, tileSize});

            if (symbol == 'w' || symbol == 'n') newWall.isDestroyable = true;
            else newWall.isDestroyable = false;
            if (symbol == 'n') newWall.isWeak = true;
            else newWall.isWeak = false;

            m_walls.push_back(newWall);
        }
    }

    float tankSize = 30.f;
    sf::Vector2f tankStartPos = {offset.x + tileSize * 2.5f, offset.y + tileSize * 2.5f};
    playerTank = std::make_unique<TankPlayer>(tankTexture, tankStartPos, tankSize);

    float enemySpeed = 100.f;

    sf::Vector2f enemyPos1 = {offset.x + map[0].size() * tileSize - tileSize * 2.5f, offset.y + tileSize * 2.5f};
    enemies.push_back(std::make_unique<TankEnemy>(tankEnemyTexture, enemyPos1, tankSize, enemySpeed));

    sf::Vector2f enemyPos2 = {offset.x + tileSize * 11.5f, offset.y + map.size() * tileSize - tileSize * 2.5f};
    enemies.push_back(std::make_unique<TankEnemy>(tankEnemyTexture, enemyPos2, tankSize, enemySpeed));

    sf::Vector2f potionPos1 = {offset.x + tileSize * 2.5f, offset.y + tileSize * 3.5f};
    m_potions.push_back(std::make_unique<Potion>(PotionType::Shield, m_potionShieldTexture, potionPos1));

    sf::Vector2f potionPos2 = {offset.x + tileSize * 14.5f, offset.y + tileSize * 10.5f};
    m_potions.push_back(std::make_unique<Potion>(PotionType::SuperBullet, m_potionSuperTexture, potionPos2));

    controlsText.setFillColor(sf::Color::White);

    controlsText.setPosition({
        width / 2.f - controlsText.getLocalBounds().size.x / 2.f,
        offset.y + mapHeight + 20.f
    });

    m_victoryText.setFont(font);
    m_victoryText.setString("VICTORY!");
    m_victoryText.setCharacterSize(80);
    m_victoryText.setFillColor(sf::Color::Green);
    sf::FloatRect textBounds = m_victoryText.getLocalBounds();
    m_victoryText.setOrigin({textBounds.size.x / 2.f, textBounds.size.y / 2.f + textBounds.position.y});
    m_victoryText.setPosition({width / 2.f, height / 2.f});

    m_defeatText.setFont(font);
    m_defeatText.setString("GAME OVER");
    m_defeatText.setCharacterSize(80);
    m_defeatText.setFillColor(sf::Color::Red);
    textBounds = m_defeatText.getLocalBounds();
    m_defeatText.setOrigin({textBounds.size.x / 2.f, textBounds.size.y / 2.f + textBounds.position.y});
    m_defeatText.setPosition({width / 2.f, height / 2.f});

    m_exitPromptText.setFont(font);
    const char* exitTextUtf8 = u8"Натисніть ESC для виходу";

    m_exitPromptText.setString(sf::String::fromUtf8(exitTextUtf8, exitTextUtf8 + std::strlen(exitTextUtf8)));    m_exitPromptText.setCharacterSize(30); // Розмір символів
    m_exitPromptText.setFillColor(sf::Color::White);
    textBounds = m_exitPromptText.getLocalBounds();

    m_exitPromptText.setOrigin({textBounds.size.x / 2.f, textBounds.size.y / 2.f + textBounds.position.y});
    m_exitPromptText.setPosition({width / 2.f, height / 2.f + 60.f});

    m_uiBackground.setSize({180.f, 60.f});
    m_uiBackground.setFillColor(sf::Color(50, 50, 50, 200));
    m_uiBackground.setPosition({width - 190.f, height - 70.f});

    m_uiShieldText.setFillColor(sf::Color::Cyan);
    m_uiShieldText.setPosition({width - 185.f, height - 68.f});

    m_uiSuperBulletText.setFillColor(sf::Color::Yellow);
    m_uiSuperBulletText.setPosition({width - 185.f, height - 48.f});
}

void FirstLevel::update(float dt) {
    if (m_currentState == LevelState::Playing) {

        const float PLAYER_BULLET_SPEED = 400.f;
        const float ENEMY_BULLET_SPEED = 350.f;

        sf::Vector2f playerPos = {-1000.f, -1000.f};
        bool playerIsAlive = (playerTank != nullptr);
        if (playerIsAlive) {
            playerPos = playerTank->getPosition();
        }

        if (playerTank) {
            playerTank->handleInput(200.f);

            if (playerTank->wantsToShoot()) {
                bool isSuper = playerTank->hasSuperBullet();
                m_bullets.push_back(std::make_unique<Bullet>(
                    m_bulletTexture, playerTank->getPosition(), playerTank->getRotation(),
                    PLAYER_BULLET_SPEED, BulletSource::Player, isSuper
                ));
                if (isSuper) {
                    playerTank->useSuperBullet();
                }
            }

            std::vector<sf::FloatRect> playerCollisionList;
            for (const auto& wall : m_walls) playerCollisionList.push_back(wall.hitbox);
            for (auto& enemy : enemies) if (!enemy->isDead()) playerCollisionList.push_back(enemy->getHitbox());
            playerTank->checkCollision(playerCollisionList, dt);
            playerTank->update(dt);
        }

        std::vector<sf::FloatRect> wallHitboxes;
        for (const auto& wall : m_walls) {
            wallHitboxes.push_back(wall.hitbox);
        }

        for (size_t i = 0; i < enemies.size(); ++i) {
            auto& currentEnemy = enemies[i];
            if (currentEnemy->isDead()) continue;

            if (currentEnemy->wantsToShoot(playerPos, wallHitboxes, playerIsAlive)) {
                m_bullets.push_back(std::make_unique<Bullet>(
                    m_bulletTexture, currentEnemy->getPosition(), currentEnemy->getRotation(),
                    ENEMY_BULLET_SPEED, BulletSource::Enemy
                ));
            }

            std::vector<sf::FloatRect> enemyCollisionList = wallHitboxes;
            if (playerTank) enemyCollisionList.push_back(playerTank->getHitbox());
            for (size_t j = 0; j < enemies.size(); ++j) {
                if (i == j || enemies[j]->isDead()) continue;
                enemyCollisionList.push_back(enemies[j]->getHitbox());
            }

            currentEnemy->update(dt, playerPos, playerIsAlive, enemyCollisionList);
        }

        if (playerTank) {
            sf::FloatRect playerHitbox = playerTank->getHitbox();
            for (auto& potion : m_potions) {
                if (!potion->isCollected() && playerHitbox.findIntersection(potion->getHitbox()).has_value()) {
                    potion->collect();
                    if (potion->getType() == PotionType::Shield) playerTank->activateShield(5.f);
                    else if (potion->getType() == PotionType::SuperBullet) playerTank->activateSuperBullet();
                }
            }
        }

        for (auto& bullet : m_bullets) {
            bullet->update(dt);
        }

        for (auto& bullet : m_bullets) {
            if (bullet->isDead()) continue;
            sf::FloatRect bulletHitbox = bullet->getHitbox();

            for (auto& wall : m_walls) {
                if (wall.isDead) continue;
                if (bulletHitbox.findIntersection(wall.hitbox).has_value()) {
                    bool breakWall = false;
                    if (wall.isWeak) breakWall = true;
                    else if (wall.isDestroyable && bullet->isSuper()) breakWall = true;

                    if (breakWall) wall.isDead = true;

                    bullet->markAsDead();
                    break;
                }
            }
            if (bullet->isDead()) continue;

            BulletSource source = bullet->getSource();
            if (source == BulletSource::Player) {
                for (auto& enemy : enemies) {
                    if (enemy->isDead()) continue;
                    if (bulletHitbox.findIntersection(enemy->getHitbox()).has_value()) {
                        bullet->markAsDead();
                        enemy->markAsDead();
                        break;
                    }
                }
            }
            else if (source == BulletSource::Enemy) {
                if (playerTank && !playerTank->isDead() && !playerTank->isInvulnerable()) {
                    if (bulletHitbox.findIntersection(playerTank->getHitbox()).has_value()) {
                        bullet->markAsDead();
                        playerTank->markAsDead();
                    }
                }
            }
        }

        m_bullets.erase(std::remove_if(m_bullets.begin(), m_bullets.end(), [](const auto& b){ return b->isDead(); }), m_bullets.end());

        enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [](const auto& e){ return e->isDead(); }), enemies.end());

        m_potions.erase(std::remove_if(m_potions.begin(), m_potions.end(), [](const auto& p){ return p->isCollected(); }), m_potions.end());

        m_walls.erase(std::remove_if(m_walls.begin(), m_walls.end(), [](const auto& w){ return w.isDead; }), m_walls.end());

        if (playerTank && playerTank->isDead()) {
            playerTank.reset();
        }

        if (!playerTank) {
            m_currentState = LevelState::Defeat;
        }
        else if (enemies.empty()) {
            m_currentState = LevelState::Victory;
        }

        if (playerTank) {
            std::stringstream ss;
            ss << "Shield: " << std::fixed << std::setprecision(1) << playerTank->getShieldTimeRemaining() << "s";
            m_uiShieldText.setString(ss.str());

            if (playerTank->hasSuperBullet()) m_uiSuperBulletText.setString("Super Bullet: READY");
            else m_uiSuperBulletText.setString("Super Bullet: ---");
        } else {
             m_uiShieldText.setString("Shield: ---");
             m_uiSuperBulletText.setString("Super Bullet: ---");
        }
    }
}

void FirstLevel::draw(sf::RenderWindow& window) {
    for (auto& bg : backgroundTiles) window.draw(bg);
    for (auto& wall : m_walls) window.draw(wall.sprite);
    for (auto& potion : m_potions) potion->draw(window);

    if (playerTank) playerTank->draw(window);
    for (auto& enemy : enemies) enemy->draw(window);
    for (auto& bullet : m_bullets) bullet->draw(window);

    window.draw(controlsText);
    window.draw(m_uiBackground);
    window.draw(m_uiShieldText);
    window.draw(m_uiSuperBulletText);

    if (m_currentState == LevelState::Victory) {
        window.draw(m_victoryText);
        window.draw(m_exitPromptText);
    }
    else if (m_currentState == LevelState::Defeat) {
        window.draw(m_defeatText);
        window.draw(m_exitPromptText);
    }
}