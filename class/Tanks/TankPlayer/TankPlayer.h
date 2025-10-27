#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/System/Clock.hpp>

class TankPlayer {
public:
    TankPlayer(const sf::Texture& texture, sf::Vector2f startPos, float size);

    void handleInput(float speed);
    void checkCollision(const std::vector<sf::FloatRect>& colliders, float dt);
    void update(float dt);
    void draw(sf::RenderWindow& window);

    sf::Vector2f getPosition() const { return sprite.getPosition(); }
    sf::FloatRect getHitbox() const;
    bool wantsToShoot();
    float getRotation() const { return sprite.getRotation().asDegrees(); }
    bool isDead() const { return m_isDead; }
    void markAsDead() { m_isDead = true; }

    void activateShield(float duration);
    void activateSuperBullet();
    void useSuperBullet();

    bool isInvulnerable() const { return m_isInvulnerable; }
    bool hasSuperBullet() const { return m_hasSuperBullet; }

    float getShieldTimeRemaining() const;

private:
    sf::Sprite sprite;
    sf::Vector2f velocity;
    float hitboxSize;
    sf::Clock m_shootTimer;
    float m_shootCooldown;
    bool m_wantsToShoot;
    bool m_isDead;

    bool m_isInvulnerable;
    sf::Clock m_shieldTimer;
    float m_shieldDuration;

    bool m_hasSuperBullet;
};