#pragma once
#include <SFML/Graphics.hpp>

enum class PotionType {
    Shield,
    SuperBullet
};

class Potion {
public:
    Potion(PotionType type, const sf::Texture& texture, sf::Vector2f pos);

    void draw(sf::RenderWindow& window);
    sf::FloatRect getHitbox() const;
    PotionType getType() const { return m_type; }

    void collect() { m_isCollected = true; }

    bool isCollected() const { return m_isCollected; }

private:
    sf::Sprite m_sprite;
    PotionType m_type;
    bool m_isCollected;
};