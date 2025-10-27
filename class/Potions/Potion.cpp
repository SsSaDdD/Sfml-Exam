#include "Potion.h"

Potion::Potion(PotionType type, const sf::Texture& texture, sf::Vector2f pos)
    : m_type(type),
    m_sprite(texture),
    m_isCollected(false)
{
    auto texSize = texture.getSize();
    float desiredSize = 25.f;
    m_sprite.setScale({desiredSize / float(texSize.x), desiredSize / float(texSize.y)});
    m_sprite.setOrigin({texSize.x / 2.f, texSize.y / 2.f});
    m_sprite.setPosition(pos);
}

void Potion::draw(sf::RenderWindow& window) {
    if (m_isCollected) return;
    window.draw(m_sprite);
}

sf::FloatRect Potion::getHitbox() const {
    return m_sprite.getGlobalBounds();
}