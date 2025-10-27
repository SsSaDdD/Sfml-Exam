#include "MenuAbout.h"
#include <iostream>

MenuAbout::MenuAbout(float width, float height) {
    if (!font.openFromFile("matherial/rob.ttf")) {
        std::cerr << "Warning: failed to open font: matherial/rob.ttf\n";
    }

    if (!backgroundTexture.loadFromFile("matherial/bgA.jpg")) {
        std::cerr << "Warning: failed to load background: matherial/bgA.jpg\n";
    } else {
        backgroundSprite.emplace(backgroundTexture);
        auto size = backgroundTexture.getSize();

        if (size.x > 0 && size.y > 0) {
            backgroundSprite->setScale(
                sf::Vector2f(width / static_cast<float>(size.x),
                height / static_cast<float>(size.y))
            );
        }
    }

    const unsigned int charSize = 28;
    std::vector<std::wstring> texts = {
        L"Управление: W A S D - движение, Пробел - выстрел",
        L"Противники: Танки-боты охотятся за вами и стреляют каждые 2 секунды",
        L"Арт: Текстуры вражеских танков были перерисованы автором",
        L"Бонусы: Собирайте уникальные зелья - Щит и Супер-пуля",
        L"Карты: Несколько разнообразных карт с разными препятствиями",
        L"Окружение: Разные типы стен - неразрушимые, 'слабые' и 'прочные'"
    };

    float blockW = 1000.f;
    float blockH = 100.f;
    float spacing = 20.f;
    float startX = (width - blockW) / 2.f;
    float startY = 200.f;

    for (size_t i = 0; i < texts.size(); ++i) {
        TextBlock b(font, texts[i], charSize);

        b.rect.setSize({blockW, blockH});
        b.rect.setPosition({startX, startY + static_cast<float>(i) * (blockH + spacing)});
        b.rect.setFillColor(sf::Color(255, 255, 255, 230));
        b.rect.setOutlineColor(sf::Color::Black);
        b.rect.setOutlineThickness(2.f);

        auto lb = b.text.getLocalBounds();

        b.text.setOrigin({lb.size.x / 2.f, lb.size.y / 2.f + lb.position.y});
        b.text.setPosition({
            b.rect.getPosition().x + blockW / 2.f,
            b.rect.getPosition().y + blockH / 2.f
        });
        b.text.setFillColor(sf::Color::Black);

        blocks.push_back(std::move(b));
    }

    backButton.emplace(font, "BACK", 40);
    backButton->setFillColor(sf::Color::Black);
    backButton->setOutlineColor(sf::Color::White);
    backButton->setOutlineThickness(2.f);
    backButton->setPosition({50.f, 40.f});
}

MenuAbout::~MenuAbout() = default;

void MenuAbout::handleEvent(const sf::Event &event, sf::RenderWindow &window) {
    if (auto moved = event.getIf<sf::Event::MouseMoved>()) {
        sf::Vector2f mousePos(static_cast<float>(moved->position.x), static_cast<float>(moved->position.y));

        for (auto &b : blocks) {
            if (b.rect.getGlobalBounds().contains(mousePos)) {
                b.rect.setFillColor(sf::Color(240, 240, 240, 255));
            } else {
                b.rect.setFillColor(sf::Color(255, 255, 255, 230));
            }
        }

        if (backButton) {
            if (backButton->getGlobalBounds().contains(mousePos))
                backButton->setFillColor(sf::Color(255, 140, 0));
            else
                backButton->setFillColor(sf::Color::Black);
        }
    }

    if (auto pressed = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (pressed->button == sf::Mouse::Button::Left) {
            sf::Vector2f clickPos(static_cast<float>(pressed->position.x), static_cast<float>(pressed->position.y));

            for (size_t i = 0; i < blocks.size(); ++i) {
                if (blocks[i].rect.getGlobalBounds().contains(clickPos)) {
                    std::cout << "Clicked about-block #" << (i + 1) << "\n";
                }
            }

            if (backButton && backButton->getGlobalBounds().contains(clickPos)) {
                backPressed = true;
            }
        }
    }
}

void MenuAbout::draw(sf::RenderWindow &window) {
    if (backgroundSprite)
        window.draw(*backgroundSprite);

    for (auto &b : blocks) {
        window.draw(b.rect);
        window.draw(b.text);
    }

    if (backButton)
        window.draw(*backButton);
}