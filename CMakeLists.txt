cmake_minimum_required(VERSION 3.10)
project(sfml_app)

set(CMAKE_CXX_STANDARD 17)

set(SFML_DIR "/opt/homebrew/lib/cmake/SFML")

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

add_executable(sfml_app main.cpp
        class/menu/menu.cpp
        class/menu/menu.h
        class/MenuLevels/MenuLevels.cpp
        class/MenuLevels/MenuLevels.h
        class/MenuAbout/MenuAbout.cpp
        class/MenuAbout/MenuAbout.h
        class/Levels/BaseLevel/BaseLevel.cpp
        class/Levels/BaseLevel/BaseLevel.h
        class/Levels/FirstLevel/FirstLevel.cpp
        class/Levels/FirstLevel/FirstLevel.h
        class/Tanks/TankPlayer/TankPlayer.cpp
        class/Tanks/TankPlayer/TankPlayer.h
        class/Tanks/TankEnemy/TankEnemy.cpp
        class/Tanks/TankEnemy/TankEnemy.h
        class/Bullet/Bullet.cpp
        class/Bullet/Bullet.h
        class/Potions/Potion.cpp
        class/Potions/Potion.h
        class/Levels/SecondLevel/SecondLevel.cpp
        class/Levels/SecondLevel/SecondLevel.h
)

target_link_libraries(sfml_app SFML::Graphics SFML::Window SFML::System)
