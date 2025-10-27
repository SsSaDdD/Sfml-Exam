#include "BaseLevel.h"
#include <iostream>

BaseLevel::BaseLevel(float width, float height)
    : backButton(font, "BACK", 48)
{
    if (!font.openFromFile("matherial/rob.ttf"))
        std::cerr << "Warning: failed to open font: matherial/rob.ttf\n";

    if (!backgroundTexture.loadFromFile("matherial/bg.jpg"))
        std::cerr << "Warning: failed to load background: matherial/bg.jpg\n";
    else {
        backgroundSprite.emplace(backgroundTexture);
        auto size = backgroundTexture.getSize();
        backgroundSprite->setScale({width / float(size.x), height / float(size.y)});
    }

    backButton.setFillColor(sf::Color::Black);
    backButton.setOutlineColor(sf::Color::White);
    backButton.setOutlineThickness(2.f);
    backButton.setPosition({50.f, 50.f});
}

void BaseLevel::handleEvent(const sf::Event& event, sf::RenderWindow& window) {
    if (auto moved = event.getIf<sf::Event::MouseMoved>()) {
        sf::Vector2f pos(float(moved->position.x), float(moved->position.y));
        if (backButton.getGlobalBounds().contains(pos))
            backButton.setFillColor(sf::Color(255, 140, 0));
        else
            backButton.setFillColor(sf::Color::Black);
    }

    if (auto click = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (click->button == sf::Mouse::Button::Left) {
            sf::Vector2f pos(float(click->position.x), float(click->position.y));
            if (backButton.getGlobalBounds().contains(pos))
                backPressed = true;
        }
    }
}

void BaseLevel::update(float) {}

void BaseLevel::draw(sf::RenderWindow& window) {
    if (backgroundSprite)
        window.draw(*backgroundSprite);
    window.draw(backButton);
}
