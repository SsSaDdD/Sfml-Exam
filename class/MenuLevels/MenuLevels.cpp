#include "MenuLevels.h"
#include <iostream>

MenuLevels::MenuLevels(float width, float height)
    : backButton(font, "BACK", 48)
{
    if (!font.openFromFile("matherial/rob.ttf"))
        std::cerr << "Warning: failed to open font: matherial/rob.ttf\n";

    if (!backgroundTexture.loadFromFile("matherial/bgL.jpg"))
        std::cerr << "Warning: failed to load background image!\n";
    else {
        backgroundSprite.emplace(backgroundTexture);
        auto size = backgroundTexture.getSize();
        if (size.x > 0 && size.y > 0) {
                backgroundSprite->setScale({width / float(size.x), height / float(size.y)});
        }
    }

    backButton.setFillColor(sf::Color::Black);
    backButton.setOutlineColor(sf::Color::White);
    backButton.setOutlineThickness(2.f);
    backButton.setPosition({50.f, 50.f});

    float blockW = 400.f, blockH = 250.f, spacing = 80.f;

    float startX = (width - (2 * blockW + spacing)) / 2.f;

    float y = height / 2.f - blockH / 2.f;

    for (int i = 0; i < 2; ++i) {
        LevelBlock b(font, "LEVEL " + std::to_string(i + 1));
        b.rect.setSize({blockW, blockH});
        b.rect.setPosition({startX + i * (blockW + spacing), y});
        b.rect.setFillColor(sf::Color(0, 0, 0, 200));
        b.rect.setOutlineColor(sf::Color::White);
        b.rect.setOutlineThickness(4.f);

        auto lb = b.label.getLocalBounds();
        b.label.setOrigin({lb.size.x / 2.f, lb.size.y / 2.f + lb.position.y});
        b.label.setPosition({
            b.rect.getPosition().x + blockW / 2.f,
            b.rect.getPosition().y + blockH / 2.f
        });
        b.label.setFillColor(sf::Color::White);

        levels.push_back(std::move(b));
    }
}

MenuLevels::~MenuLevels() = default;

void MenuLevels::handleEvent(const sf::Event& event, sf::RenderWindow& window) {
    if (auto moved = event.getIf<sf::Event::MouseMoved>()) {
        sf::Vector2f mousePos(float(moved->position.x), float(moved->position.y));
        selectedIndex = -1;

        for (size_t i = 0; i < levels.size(); ++i) {
            if (levels[i].rect.getGlobalBounds().contains(mousePos)) {
                levels[i].rect.setFillColor(sf::Color(80, 80, 80, 255));
                selectedIndex = static_cast<int>(i);
            } else {
                levels[i].rect.setFillColor(sf::Color(0, 0, 0, 200));
            }
        }

        if (backButton.getGlobalBounds().contains(mousePos))
            backButton.setFillColor(sf::Color(255, 140, 0));
        else
            backButton.setFillColor(sf::Color::Black);
    }

    if (auto pressed = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (pressed->button == sf::Mouse::Button::Left) {
            sf::Vector2f mousePos(float(pressed->position.x), float(pressed->position.y));

            if (backButton.getGlobalBounds().contains(mousePos)) {
                backPressed = true;
                return;
            }

            if (selectedIndex >= 0) {
                selectedLevel = selectedIndex;
                std::cout << "Selected LEVEL " << (selectedLevel + 1) << "\n";
            }
        }
    }
}

void MenuLevels::draw(sf::RenderWindow& window) {
    if (backgroundSprite)
        window.draw(*backgroundSprite);

    for (auto& b : levels) {
        window.draw(b.rect);
        window.draw(b.label);
    }

    window.draw(backButton);
}