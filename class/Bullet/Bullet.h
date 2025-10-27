#pragma once
#include <SFML/Graphics.hpp>

enum class BulletSource {
    Player,
    Enemy
};

class Bullet {
public:
    Bullet(const sf::Texture& texture, sf::Vector2f pos, float angleDegrees, float speed, BulletSource source, bool isSuper = false);

    void update(float dt);
    void draw(sf::RenderWindow& window);
    sf::FloatRect getHitbox() const;

    void markAsDead() { m_isDead = true; }
    bool isDead() const { return m_isDead; }
    BulletSource getSource() const { return m_source; }

    bool isSuper() const { return m_isSuper; }

private:
    sf::Sprite m_sprite;
    sf::Vector2f m_velocity;
    BulletSource m_source;
    bool m_isDead = false;
    float m_hitboxSize;

    bool m_isSuper;
};