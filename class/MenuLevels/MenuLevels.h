#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <optional>

struct LevelBlock {
    sf::RectangleShape rect;
    sf::Text label;

    LevelBlock(const sf::Font& font, const std::string& text)
        : label(font, text, 48) {}
};

class MenuLevels {
public:
    MenuLevels(float width, float height);
    ~MenuLevels();

    void handleEvent(const sf::Event& event, sf::RenderWindow& window);
    void draw(sf::RenderWindow& window);

    bool isBackPressed() const { return backPressed; }
    void resetBackPressed() { backPressed = false; }

    int getSelectedLevel() const { return selectedLevel; }
    void resetSelectedLevel() { selectedLevel = -1; }

private:
    sf::Font font;
    sf::Texture backgroundTexture;
    std::optional<sf::Sprite> backgroundSprite;

    std::vector<LevelBlock> levels;
    int selectedIndex = -1;
    int selectedLevel = -1;

    sf::Text backButton;
    bool backPressed = false;
};
