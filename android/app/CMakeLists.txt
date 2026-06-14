cmake_minimum_required(VERSION 3.22.1)

project("fsloume")

# Retrieve SFML
include(FetchContent)
FetchContent_Declare(SFML
       GIT_REPOSITORY https://github.com/SFML/SFML.git
       GIT_TAG 3.1.0
       GIT_SHALLOW ON
       EXCLUDE_FROM_ALL
       SYSTEM)
FetchContent_MakeAvailable(SFML)

add_library(
        ${CMAKE_PROJECT_NAME}
        SHARED
        ../../game/entities/ball.cpp
        ../../game/entities/cloudzone.cpp
        ../../game/entities/dangerpt.cpp
        ../../game/entities/eye.cpp
        ../../game/entities/net.cpp
        ../../game/entities/particlegenerator.cpp
        ../../game/entities/path.cpp
        ../../game/entities/shockwave.cpp
        ../../game/entities/slime.cpp
        ../../game/tools/ia.cpp
        ../../game/tools/input.cpp
        ../../game/tools/unique_drawable.cpp
        ../../game/tools/utils.cpp
        ../../game/ui/background.cpp
        ../../game/ui/button.cpp
        ../../game/ui/counter.cpp
        ../../game/ui/menu.cpp
        ../../game/ui/target.cpp
        ../../game/board.cpp
        ../../game/config.cpp
        ../../game/rc_manager.cpp
        ../../game/render_board.cpp
        ../../game/sloume_application.cpp
        ../../game/sloume_game.cpp
        ../../build/rc/8bitoperator.ttf.c
        ../../build/rc/cloud1.png.c
        ../../build/rc/cloud2.png.c
        ../../build/rc/raindrop.png.c
        ../../build/rc/snowflake.png.c
        ../../build/rc/star.png.c
        ../../main.cpp
)

set_property(TARGET ${CMAKE_PROJECT_NAME} PROPERTY CXX_STANDARD 20)

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE ../../game/)
target_link_libraries(${CMAKE_PROJECT_NAME} SFML::Graphics SFML::Main)