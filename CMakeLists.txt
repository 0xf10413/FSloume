cmake_minimum_required(VERSION 3.28)

project(fsloume)

# Enable clang completion data
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Needed to make sure every object file is in PIC mode
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

## Ensure SFML will be available
include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
# We have to force this value to force SFML to generate .so files...
set (BUILD_SHARED_LIBS ON)
FetchContent_MakeAvailable(SFML)

## Ensure Catch2 will be available
include(FetchContent)
FetchContent_Declare(Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.15.1
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(Catch2)

# Add headers folder to all targets
include_directories(game)

## Config framework
# TODO: generate files as proper intermediate files
add_custom_command(
    OUTPUT
    ${CMAKE_CURRENT_SOURCE_DIR}/game/config.h
    ${CMAKE_CURRENT_SOURCE_DIR}/game/config.cpp
    COMMAND
    uv run
        --project ./tools
        generate_config
        config.toml
        game/config.h
        game/config.cpp
    DEPENDS config.toml
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)

add_library(
    sloume-config
    OBJECT
    ${CMAKE_CURRENT_SOURCE_DIR}/game/config.cpp
    # TODO: declare .h files here
)

## Resource framework
# TODO: move this lower when this is a proper lib
add_library(
    sloume
    SHARED
)

set (
    RESOURCE_FILES
    rc/8bitoperator.ttf
    rc/cloud1.png
    rc/cloud2.png
    rc/raindrop.png
    rc/snowflake.png
    rc/star.png
)

# TODO: make this a proper intermediate build file
# TODO: merge with rc.cpp to limit duplication
add_custom_command(
    OUTPUT
    ${CMAKE_CURRENT_SOURCE_DIR}/game/rc.h
    COMMAND
    uv run
        --project ./tools
        objectify
        rc2h
        rc
        game/rc.h
    DEPENDS
    ${RESOURCE_FILES}
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)

# TODO: make this a proper intermediate build file
# TODO: merge with rc.h to limit duplication
add_custom_command(
    OUTPUT
    ${CMAKE_CURRENT_SOURCE_DIR}/game/rc_manager.inc
    COMMAND
    uv run
        --project ./tools
        objectify
        rc2cpp
        rc
        game/rc_manager.inc
    DEPENDS
    ${RESOURCE_FILES}
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)

foreach(RESOURCE_FILE ${RESOURCE_FILES})
    add_custom_command(
        OUTPUT
        ${CMAKE_BINARY_DIR}/${RESOURCE_FILE}.c
        COMMAND
        uv run
            --project ./tools
            objectify
            rc2c
            ${RESOURCE_FILE}
            ${CMAKE_BINARY_DIR}/${RESOURCE_FILE}.c
        DEPENDS
        ${CMAKE_CURRENT_SOURCE_DIR}/${RESOURCE_FILE}
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    )

    set_source_files_properties(
        ${CMAKE_BINARY_DIR}/${RESOURCE_FILE}.c
        PROPERTIES
        COMPILE_OPTIONS "${FSLOUME_C_WARNINGS}"
    )

    target_sources(
        sloume
        PRIVATE
        ${CMAKE_BINARY_DIR}/${RESOURCE_FILE}.c
    )
endforeach()

## Main library with all functional code, except entrypoint
target_compile_features(sloume PRIVATE cxx_std_20)

set(
    FSLOUME_CXX_WARNINGS
    -Wall
    -Wextra
    -Werror
    -pedantic
    -Wshadow
    -Wunreachable-code
)

set (
    FSLOUME_C_WARNINGS
    -Wall
    -Wextra
    -Werror
    -pedantic
    -Wshadow
    -Wpointer-arith
    -Wcast-qual
    -Wstrict-prototypes
    -Wmissing-prototypes
    -Wfloat-equal
    -Wundef
    -Wpointer-arith
    -Wcast-align
)

target_compile_options(
    sloume
    PRIVATE
    ${FSLOUME_CXX_WARNINGS}
)

target_sources(
    sloume
    PRIVATE
    game/entities/ball.cpp
    game/entities/cloudzone.cpp
    game/entities/dangerpt.cpp
    game/entities/eye.cpp
    game/entities/net.cpp
    game/entities/particlegenerator.cpp
    game/entities/path.cpp
    game/entities/shockwave.cpp
    game/entities/slime.cpp
    game/tools/ia.cpp
    game/tools/input.cpp
    game/tools/unique_drawable.cpp
    game/tools/utils.cpp
    game/ui/background.cpp
    game/ui/button.cpp
    game/ui/counter.cpp
    game/ui/menu.cpp
    game/ui/target.cpp
    game/board.cpp
    game/rc_manager.cpp
    game/rc_manager.inc
    game/render_board.cpp
    game/sloume_application.cpp
    game/sloume_game.cpp
    game/rc.h # TODO: remove, somehow
)

target_link_libraries(
    sloume
    PUBLIC
    SFML::Graphics
    sloume-config
)

# Ensure that build/rc folder is created at config time
# TODO: surely there's a better way to handle this...
file(
    MAKE_DIRECTORY
    ${CMAKE_BINARY_DIR}/rc/
)

# Final game binary
add_executable(fsloume)
target_sources(
    fsloume
    PRIVATE
    main.cpp
)
target_link_libraries(
    fsloume
    PRIVATE
    sloume
)

# Test binaries
add_executable(
    test
    tests/all_tests.cpp
    tests/utils/collideCircleWithPoint.cpp
    tests/utils/collideTwoCircles.cpp
    tests/utils/collideTwoSegments.cpp
    tests/utils/isTriangleDirect.cpp
    tests/utils/sf_vector2f_extension.cpp
)
target_compile_options(
    test
    PRIVATE
    ${FSLOUME_CXX_WARNINGS}
)
target_link_libraries(
    test
    PRIVATE
    sloume
    Catch2::Catch2WithMain
)


if (DEFINED CMAKE_ANDROID_NDK)
# Game library for Android
add_library(
    sloume-android
    SHARED
    main.cpp
)
target_link_libraries(
    sloume-android
    sloume
    SFML::Graphics SFML::Main
)
endif()

# TODO: clang-format target?
# TODO: python bindings?
# TODO: valgrind/gcov/cgdb integration?