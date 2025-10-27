#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>

class Menu {
public:
    Menu(float width, float height);
    ~Menu();

    void handleEvent(const sf::Event& event, sf::RenderWindow& window);
    void draw(sf::RenderWindow& window);

    bool wasLevelSelectPressed() const { return levelSelectPressed; }
    void resetLevelSelect() { levelSelectPressed = false; }

    bool wasAboutPressed() const { return aboutPressed; }
    void resetAbout() { aboutPressed = false; }

private:
    sf::Font font;

    std::unique_ptr<sf::Sprite> backgroundSprite;
    sf::Texture backgroundTexture;

    std::vector<sf::Text> buttons;
    int selectedIndex = -1;

    bool levelSelectPressed = false;
    bool aboutPressed = false;
};
