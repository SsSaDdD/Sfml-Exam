#pragma once
#include <SFML/Graphics.hpp>
#include <optional>

class BaseLevel {
public:
    BaseLevel(float width, float height);
    virtual ~BaseLevel() = default;

    virtual void handleEvent(const sf::Event& event, sf::RenderWindow& window);
    virtual void update(float dt);
    virtual void draw(sf::RenderWindow& window);

    bool isBackPressed() const { return backPressed; }
    void resetBackPressed() { backPressed = false; }

protected:
    sf::Font font;
    sf::Texture backgroundTexture;
    std::optional<sf::Sprite> backgroundSprite;
    sf::Text backButton;
    bool backPressed = false;
};
