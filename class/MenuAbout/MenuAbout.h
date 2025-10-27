#pragma once
#include <SFML/Graphics.hpp>
#include <optional>
#include <vector>

struct TextBlock {
    sf::RectangleShape rect;
    sf::Text text;

    TextBlock(const sf::Font& font, const std::wstring& s, unsigned int charSize)
        : text(font, sf::String(s), charSize)
    {}
};

class MenuAbout {
public:
    MenuAbout(float width, float height);

    ~MenuAbout();

    void handleEvent(const sf::Event &event, sf::RenderWindow &window);

    void draw(sf::RenderWindow &window);

    bool isBackPressed() const { return backPressed; }

    void resetBackPressed() { backPressed = false; }

private:
    sf::Font font;
    sf::Texture backgroundTexture;
    std::optional<sf::Sprite> backgroundSprite;

    std::vector<TextBlock> blocks;

    std::optional<sf::Text> backButton;
    bool backPressed = false;
};