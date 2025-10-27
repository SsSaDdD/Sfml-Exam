#include "Bullet.h"
#include <cmath>

namespace {
    float PI = 3.1415926535f;
    float degToRad(float degrees) {
        return degrees * PI / 180.f;
    }
}

Bullet::Bullet(const sf::Texture& texture, sf::Vector2f pos, float angleDegrees, float speed, BulletSource source, bool isSuper)
    : m_sprite(texture),
    m_source(source),
    m_isDead(false),
    m_hitboxSize(8.f),
    m_isSuper(isSuper)
{
    auto texSize = texture.getSize();
    float desiredSpriteSize = 10.f;

    m_sprite.setScale({desiredSpriteSize / float(texSize.x), desiredSpriteSize / float(texSize.y)});
    m_sprite.setOrigin({texSize.x / 2.f, texSize.y / 2.f});
    m_sprite.setPosition(pos);
    m_sprite.setRotation(sf::degrees(angleDegrees));

    float angleRadians = degToRad(angleDegrees - 90.f);

    m_velocity.x = std::cos(angleRadians) * speed;
    m_velocity.y = std::sin(angleRadians) * speed;
}

sf::FloatRect Bullet::getHitbox() const {
    sf::Vector2f pos = m_sprite.getPosition();
    return sf::FloatRect(
        {pos.x - m_hitboxSize / 2.f, pos.y - m_hitboxSize / 2.f},
        {m_hitboxSize, m_hitboxSize}
    );
}

void Bullet::update(float dt) {
    if (m_isDead) return;
    m_sprite.move(m_velocity * dt);
}

void Bullet::draw(sf::RenderWindow& window) {
    if (m_isDead) return;
    window.draw(m_sprite);
}