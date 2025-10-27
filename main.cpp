#include <SFML/Graphics.hpp>
#include "class/menu/menu.h"
#include "class/MenuLevels/MenuLevels.h"
#include "class/MenuAbout/MenuAbout.h"
#include "class/Levels/FirstLevel/FirstLevel.h"
#include "class/Levels/SecondLevel/SecondLevel.h"

enum class GameState {
    MainMenu,
    LevelSelect,
    InLevel_1,
    InLevel_2,
    About
};

int main() {
    sf::VideoMode mode({1800u, 1600u});
    sf::RenderWindow window(mode, "2.5D Game", sf::Style::Default);

    GameState state = GameState::MainMenu;

    Menu mainMenu(window.getSize().x, window.getSize().y);
    MenuLevels levelMenu(window.getSize().x, window.getSize().y);
    MenuAbout aboutMenu(window.getSize().x, window.getSize().y);

    std::unique_ptr<FirstLevel> currentLvl1;
    std::unique_ptr<SecondLevel> currentLvl2;

    sf::Clock clock;

    while (window.isOpen()) {
        while (auto eventOpt = window.pollEvent()) {
            sf::Event event = *eventOpt;

            if (event.getIf<sf::Event::Closed>())
                window.close();

            if (state == GameState::MainMenu) {
                mainMenu.handleEvent(event, window);
                if (mainMenu.wasLevelSelectPressed()) { state = GameState::LevelSelect; mainMenu.resetLevelSelect(); }
                if (mainMenu.wasAboutPressed()) { state = GameState::About; mainMenu.resetAbout(); }
            }
            else if (state == GameState::LevelSelect) {
                levelMenu.handleEvent(event, window);
                if (levelMenu.isBackPressed()) { state = GameState::MainMenu; levelMenu.resetBackPressed(); }

                int selected = levelMenu.getSelectedLevel();
                if (selected == 0) {
                    currentLvl1 = std::make_unique<FirstLevel>(window.getSize().x, window.getSize().y);
                    state = GameState::InLevel_1;
                    levelMenu.resetSelectedLevel();
                } else if (selected == 1) {
                    currentLvl2 = std::make_unique<SecondLevel>(window.getSize().x, window.getSize().y);
                    state = GameState::InLevel_2;
                    levelMenu.resetSelectedLevel();
                }
            }
            else if (state == GameState::About) {
                aboutMenu.handleEvent(event, window);
                if (aboutMenu.isBackPressed()) { state = GameState::MainMenu; aboutMenu.resetBackPressed(); }
            }

            else if (state == GameState::InLevel_1 || state == GameState::InLevel_2) {
                if (auto key = event.getIf<sf::Event::KeyPressed>()) {
                    if (key->scancode == sf::Keyboard::Scancode::Escape) {
                        state = GameState::LevelSelect;
                        currentLvl1.reset();
                        currentLvl2.reset();
                    }
                }
            }
        }

        float dt = clock.restart().asSeconds();

        window.clear();

        if (state == GameState::MainMenu) {
            mainMenu.draw(window);
        } else if (state == GameState::LevelSelect) {
            levelMenu.draw(window);
        } else if (state == GameState::About) {
            aboutMenu.draw(window);
        } else if (state == GameState::InLevel_1) {
            if (currentLvl1) {
                if (currentLvl1->getState() == LevelState::Playing) {
                    currentLvl1->update(dt);
                }
                currentLvl1->draw(window);
            }
        } else if (state == GameState::InLevel_2) {
            if (currentLvl2) {
                if (currentLvl2->getState() == LevelState::Playing) {
                    currentLvl2->update(dt);
                }
                currentLvl2->draw(window);
            }
        }

        window.display();
    }

    return 0;
}