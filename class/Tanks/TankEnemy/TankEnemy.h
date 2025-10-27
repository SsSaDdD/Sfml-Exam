#pragma once
#include <SFML/Graphics.hpp>

enum class AIState {
    HUNTING,
    AVOIDING,
    IDLE
};


class TankEnemy {
public:
    TankEnemy(const sf::Texture& texture, sf::Vector2f startPos, float size, float speed);

    void update(float dt, sf::Vector2f playerPosition, bool playerIsAlive, const std::vector<sf::FloatRect>& colliders);

    bool wantsToShoot(sf::Vector2f playerPosition, const std::vector<sf::FloatRect>& colliders, bool playerIsAlive);

    void draw(sf::RenderWindow& window);
    sf::FloatRect getHitbox() const;
    sf::Vector2f getPosition() const { return sprite.getPosition(); }
    float getRotation() const { return sprite.getRotation().asDegrees(); }

    bool isDead() const { return m_isDead; }
    void markAsDead() { m_isDead = true; }

private:
    void setRandomDirection();

    bool canSeePlayer(sf::Vector2f playerPosition, const std::vector<sf::FloatRect>& colliders);

    sf::Sprite sprite;
    sf::Vector2f velocity;
    float speed;
    float hitboxSize;

    sf::Clock shootCooldownTimer;
    float shootCooldown;

    bool m_isDead;

    AIState m_state;
    sf::Clock m_stateTimer;
    float m_avoidDuration;
};