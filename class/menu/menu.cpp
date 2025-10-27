#include "menu.h"
#include <iostream>
#include <memory>

Menu::Menu(float width, float height) {
    if (!backgroundTexture.loadFromFile("matherial/bg.jpg")) {
        std::cerr << "Failed to load background: matherial/bg.jpg\n";
    } else {
        backgroundSprite = std::make_unique<sf::Sprite>(backgroundTexture);
        sf::Vector2u textureSize = backgroundTexture.getSize();
        backgroundSprite->setScale(
            sf::Vector2f(width / static_cast<float>(textureSize.x),
            height / static_cast<float>(textureSize.y))
        );
    }

    if (!font.openFromFile("matherial/rob.ttf")) {
        std::cerr << "Failed to load font: matherial/rob.ttf\n";
    }

    std::vector<std::string> labels = {"LEVEL SELECT", "ABOUT", "EXIT"};
    for (size_t i = 0; i < labels.size(); ++i) {
        sf::Text text(font);
        text.setFont(font);
        text.setString(labels[i]);
        text.setCharacterSize(64);
        text.setFillColor(sf::Color::Black);
        text.setOutlineColor(sf::Color::White);
        text.setOutlineThickness(2.f);
        text.setPosition({width / 2.f - 200.f, height / 3.f + i * 100.f});
        buttons.push_back(text);
    }
}

Menu::~Menu() = default;

void Menu::handleEvent(const sf::Event& event, sf::RenderWindow& window) {
    if (const auto* moved = event.getIf<sf::Event::MouseMoved>()) {
        sf::Vector2f mousePos(static_cast<float>(moved->position.x),
        static_cast<float>(moved->position.y));

        selectedIndex = -1;
        for (size_t i = 0; i < buttons.size(); ++i) {
            if (buttons[i].getGlobalBounds().contains(mousePos)) {
                buttons[i].setFillColor(sf::Color(255, 140, 0));
                selectedIndex = static_cast<int>(i);
            } else {
                buttons[i].setFillColor(sf::Color::Black);
            }
        }
    }

    if (auto pressed = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (pressed->button == sf::Mouse::Button::Left && selectedIndex >= 0) {
            switch (selectedIndex) {
                case 0:
                    std::cout << "Level select\n";
                    levelSelectPressed = true;
                    break;
                case 1:
                    std::cout << "About project\n";
                    aboutPressed = true;
                    break;
                case 2:
                    window.close();
                    break;
            }
        }
    }
}

void Menu::draw(sf::RenderWindow& window) {
    if (backgroundSprite)
        window.draw(*backgroundSprite);
    for (auto& b : buttons)
        window.draw(b);
}
