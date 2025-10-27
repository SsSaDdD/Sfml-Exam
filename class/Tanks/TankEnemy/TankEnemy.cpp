#include "TankEnemy.h"
#include <cmath>
#include <optional>
#include <random>

namespace {
    std::random_device rd;
    std::mt19937 gen(rd());

    int randomInt(int min, int max) {
        std::uniform_int_distribution<> dis(min, max);
        return dis(gen);
    }
}


TankEnemy::TankEnemy(const sf::Texture& texture, sf::Vector2f startPos, float size, float speed)
    : sprite(texture),
        velocity(0.f, 0.f),
        speed(speed),
        hitboxSize(size * 0.8f),
        shootCooldown(2.0f),
        m_isDead(false),
        m_state(AIState::HUNTING),
        m_avoidDuration(0.5f + (randomInt(0, 5) / 10.f))
{
    auto texSize = texture.getSize();
    sprite.setScale({size / float(texSize.x), size / float(texSize.y)});
    sprite.setOrigin({texSize.x / 2.f, texSize.y / 2.f});
    sprite.setPosition(startPos);

    setRandomDirection();
    shootCooldownTimer.restart();
}

sf::FloatRect TankEnemy::getHitbox() const {
    sf::Vector2f pos = sprite.getPosition();
    sf::Vector2f hitboxPos = {pos.x - hitboxSize / 2.f, pos.y - hitboxSize / 2.f};
    sf::Vector2f hitboxDim = {hitboxSize, hitboxSize};
    return sf::FloatRect(hitboxPos, hitboxDim);
}

void TankEnemy::setRandomDirection() {
    int direction = randomInt(0, 3);

    switch (direction) {
        case 0:
            velocity = {0.f, -speed};
            sprite.setRotation(sf::degrees(0.f));
            break;
        case 1:
            velocity = {0.f, speed};
            sprite.setRotation(sf::degrees(180.f));
            break;
        case 2:
            velocity = {-speed, 0.f};
            sprite.setRotation(sf::degrees(270.f));
            break;
        case 3:
            velocity = {speed, 0.f};
            sprite.setRotation(sf::degrees(90.f));
            break;
    }
}

void TankEnemy::update(float dt, sf::Vector2f playerPosition, bool playerIsAlive, const std::vector<sf::FloatRect>& colliders) {

    if (!playerIsAlive) {
        m_state = AIState::IDLE;
    }

    if (m_state == AIState::IDLE) {
        velocity = {0.f, 0.f};
        sprite.move(velocity * dt);
        return;
    }

    if (m_state == AIState::AVOIDING && m_stateTimer.getElapsedTime().asSeconds() > m_avoidDuration) {
        m_state = AIState::HUNTING;
    }

    if (m_state == AIState::HUNTING) {
        sf::Vector2f myPos = getPosition();
        sf::Vector2f delta = playerPosition - myPos;

        if (std::abs(delta.x) > std::abs(delta.y)) {
            velocity = {std::copysign(speed, delta.x), 0.f};
            sprite.setRotation(sf::degrees(delta.x > 0 ? 90.f : 270.f));
        } else {
            velocity = {0.f, std::copysign(speed, delta.y)};
            sprite.setRotation(sf::degrees(delta.y > 0 ? 180.f : 0.f));
        }
    }

    sf::FloatRect nextHitboxX = getHitbox();
    nextHitboxX.position.x += velocity.x * dt;
    bool collisionX = false;
    for (const auto& wall : colliders) {
        if (nextHitboxX.findIntersection(wall).has_value()) {
            collisionX = true;
            break;
        }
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

    if ((velocity.x != 0.f && collisionX) || (velocity.y != 0.f && collisionY)) {
        if (m_state == AIState::HUNTING) {
            m_state = AIState::AVOIDING;
            m_stateTimer.restart();
            setRandomDirection();
        }
        else if (m_state == AIState::AVOIDING) {
            m_stateTimer.restart();
            setRandomDirection();
        }
    }

    sprite.move(velocity * dt);
}

bool TankEnemy::canSeePlayer(sf::Vector2f playerPosition, const std::vector<sf::FloatRect>& colliders) {
    sf::Vector2f myPos = getPosition();
    float myRotation = getRotation();
    sf::FloatRect ray;
    const float rayThickness = 4.f;
    const float rayLength = 1000.f;
    bool playerInLine = false;
    float deltaX = std::abs(playerPosition.x - myPos.x);
    float deltaY = std::abs(playerPosition.y - myPos.y);

    if (myRotation == 0.f) {
        if (deltaX < hitboxSize / 2.f && playerPosition.y < myPos.y) {
            ray = sf::FloatRect({myPos.x - rayThickness / 2.f, myPos.y - rayLength}, {rayThickness, rayLength});
            playerInLine = true;
        }
    } else if (myRotation == 180.f) {
        if (deltaX < hitboxSize / 2.f && playerPosition.y > myPos.y) {
            ray = sf::FloatRect({myPos.x - rayThickness / 2.f, myPos.y}, {rayThickness, rayLength});
            playerInLine = true;
        }
    } else if (myRotation == 270.f) {
        if (deltaY < hitboxSize / 2.f && playerPosition.x < myPos.x) {
            ray = sf::FloatRect({myPos.x - rayLength, myPos.y - rayThickness / 2.f}, {rayLength, rayThickness});
            playerInLine = true;
        }
    } else if (myRotation == 90.f) {
        if (deltaY < hitboxSize / 2.f && playerPosition.x > myPos.x) {
            ray = sf::FloatRect({myPos.x, myPos.y - rayThickness / 2.f}, {rayLength, rayThickness});
            playerInLine = true;
        }
    }

    if (!playerInLine) {
        return false;
    }

    for (const auto& wall : colliders) {
        if (ray.findIntersection(wall).has_value()) {
            sf::FloatRect playerHitbox(playerPosition, {hitboxSize, hitboxSize});
            playerHitbox.position -= {hitboxSize / 2.f, hitboxSize / 2.f};
            if (ray.findIntersection(playerHitbox).has_value()) {
                sf::Vector2f wallCenter = {wall.position.x + wall.size.x / 2.f, wall.position.y + wall.size.y / 2.f};
                float distToWall = (wallCenter.x - myPos.x) * (wallCenter.x - myPos.x) + (wallCenter.y - myPos.y) * (wallCenter.y - myPos.y);
                float distToPlayer = (playerPosition.x - myPos.x) * (playerPosition.x - myPos.x) + (playerPosition.y - myPos.y) * (playerPosition.y - myPos.y);
                if (distToWall < distToPlayer) {
                    return false;
                }
            } else {
                    return false;
            }
        }
    }
    return true;
}

bool TankEnemy::wantsToShoot(sf::Vector2f playerPosition, const std::vector<sf::FloatRect>& colliders, bool playerIsAlive) {
    if (!playerIsAlive) {
        return false;
    }

    if (shootCooldownTimer.getElapsedTime().asSeconds() > shootCooldown) {
        if (canSeePlayer(playerPosition, colliders)) {
            shootCooldownTimer.restart();
            return true;
        }
    }
    return false;
}

void TankEnemy::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}