#include "TankPlayer.h"
#include <cmath>
#include <optional>

TankPlayer::TankPlayer(const sf::Texture& texture, sf::Vector2f startPos, float size)
    : sprite(texture),
        velocity(0.f, 0.f),
        hitboxSize(size * 0.8f),
        m_shootCooldown(1.0f),
        m_wantsToShoot(false),
        m_isDead(false),
        m_isInvulnerable(false),
        m_shieldDuration(0.f),
        m_hasSuperBullet(false)
{
    auto texSize = texture.getSize();
    sprite.setScale({size / float(texSize.x), size / float(texSize.y)});
    sprite.setOrigin({texSize.x / 2.f, texSize.y / 2.f});
    sprite.setPosition(startPos);

    m_shootTimer.restart();
}

sf::FloatRect TankPlayer::getHitbox() const {
    sf::Vector2f pos = sprite.getPosition();
    sf::Vector2f hitboxPos = {pos.x - hitboxSize / 2.f, pos.y - hitboxSize / 2.f};
    sf::Vector2f hitboxDim = {hitboxSize, hitboxSize};
    return sf::FloatRect(hitboxPos, hitboxDim);
}

void TankPlayer::handleInput(float speed) {
    velocity = {0.f, 0.f};
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
        velocity.y -= 1.f;
        sprite.setRotation(sf::degrees(0.f));
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
        velocity.y += 1.f;
        sprite.setRotation(sf::degrees(180.f));
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
        velocity.x -= 1.f;
        sprite.setRotation(sf::degrees(270.f));
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
        velocity.x += 1.f;
        sprite.setRotation(sf::degrees(90.f));
    }

    m_wantsToShoot = false;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)) {
        if (m_shootTimer.getElapsedTime().asSeconds() > m_shootCooldown) {
            m_wantsToShoot = true;
            m_shootTimer.restart();
        }
    }

    if (velocity.x != 0.f && velocity.y != 0.f)
        velocity /= std::sqrt(2.f);
    velocity *= speed;
}

void TankPlayer::checkCollision(const std::vector<sf::FloatRect>& colliders, float dt)
{
    sf::FloatRect nextHitboxX = getHitbox();
    nextHitboxX.position.x += velocity.x * dt;

    bool collisionX = false;
    for (const auto& wall : colliders) {
        if (nextHitboxX.findIntersection(wall).has_value()) {
            collisionX = true;
            break;
        }
    }
    if (collisionX) {
        velocity.x = 0.f;
    }

    sf::FloatRect nextHitboxY = getHitbox();
    nextHitboxY.position.y += velocity.y * dt;

    bool collisionY = false;
    for (const auto& wall : colliders) {
        if (nextHitboxY.findIntersection(wall).has_value()) {
            collisionY = true;
            break;
        }
    }
    if (collisionY) {
        velocity.y = 0.f;
    }
}

void TankPlayer::update(float dt) {
    sprite.move(velocity * dt);

    if (m_isInvulnerable) {
        if (m_shieldTimer.getElapsedTime().asSeconds() > m_shieldDuration) {
            m_isInvulnerable = false;
        }
    }
}

void TankPlayer::draw(sf::RenderWindow& window) {
    if (m_isInvulnerable) {
        sprite.setColor(sf::Color(255, 255, 255, 128));
    } else {
        sprite.setColor(sf::Color::White);
    }

    window.draw(sprite);

    sprite.setColor(sf::Color::White);
}

bool TankPlayer::wantsToShoot() {
    return m_wantsToShoot;
}

void TankPlayer::activateShield(float duration) {
    m_isInvulnerable = true;
    m_shieldDuration = duration;
    m_shieldTimer.restart();
}

void TankPlayer::activateSuperBullet() {
    m_hasSuperBullet = true;
}

void TankPlayer::useSuperBullet() {
    m_hasSuperBullet = false;
}

float TankPlayer::getShieldTimeRemaining() const {
    if (!m_isInvulnerable) {
        return 0.f;
    }
    float remaining = m_shieldDuration - m_shieldTimer.getElapsedTime().asSeconds();
    return (remaining > 0.f) ? remaining : 0.f;
}
