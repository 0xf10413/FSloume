cmake_minimum_required(VERSION 3.28)

project(fsloume)

###################
## General setup ##
###################

# Enable clang completion data
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Needed to make sure every object file is in PIC mode
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# We have to force this value to force SFML to generate .so files...
set (BUILD_SHARED_LIBS ON)

# Add headers folder to all targets
include_directories(game)

# Generic compile flags (C++)
set(
    FSLOUME_CXX_WARNINGS
    -Wall
    -Wextra
    -Werror
    -pedantic
    -Wshadow
    -Wunreachable-code
)

# Generic compile flags (C)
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

###########################
## External dependencies ##
###########################

## Ensure SFML will be available
include(FetchContent)
# The game uses neither the audio nor the network modules
set(SFML_BUILD_AUDIO OFF)
set(SFML_BUILD_NETWORK OFF)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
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

######################
## Config framework ##
######################

set(
    SLOUME_CONFIG_GENERATED_FOLDER
    ${CMAKE_CURRENT_BINARY_DIR}/config
)

add_library(
    sloume-config
    OBJECT
    config/config.cpp
)

# For constinit
target_compile_features(sloume-config PUBLIC cxx_std_20)

# Make sure the build folder actually exists
add_custom_target(
    sloume-config-generated-folder ALL
    COMMAND ${CMAKE_COMMAND} -E make_directory ${SLOUME_CONFIG_GENERATED_FOLDER}
)

add_dependencies(
    sloume-config
    sloume-config-generated-folder
)

add_custom_command(
    OUTPUT
    config/config.h
    config/config.cpp
    COMMAND
    uv run
        --project ./tools
        generate_config
        config.toml
        ${SLOUME_CONFIG_GENERATED_FOLDER}/config.h
        ${SLOUME_CONFIG_GENERATED_FOLDER}/config.cpp
    DEPENDS config.toml
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)

target_include_directories(
    sloume-config
    PUBLIC
    ${SLOUME_CONFIG_GENERATED_FOLDER}
)

# Config files use SFML headers and some structs...
target_link_libraries(
    sloume-config
    PUBLIC
    SFML::Graphics
)

########################
## Resource framework ##
########################

add_library(
    sloume-resources
    OBJECT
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

set(
    SLOUME_RESOURCES_GENERATED_FOLDER
    ${CMAKE_CURRENT_BINARY_DIR}/resources
)

target_include_directories(
    sloume-resources
    PUBLIC
    ${SLOUME_RESOURCES_GENERATED_FOLDER}
)

# Ensure generated folder actually exists
add_custom_target(
    sloume-resources-generated-folder ALL
    COMMAND ${CMAKE_COMMAND} -E make_directory ${SLOUME_RESOURCES_GENERATED_FOLDER}
)

add_dependencies(
    sloume-resources
    sloume-resources-generated-folder
)

add_custom_command(
    OUTPUT
    resources/rc.h
    resources/rc.c
    resources/rc_manager.inc
    COMMAND
    uv run
        --project ./tools
        objectify
        rc/
        ${SLOUME_RESOURCES_GENERATED_FOLDER}/
    DEPENDS
    ${RESOURCE_FILES}
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)

set_source_files_properties(
    resources/rc.c
    PROPERTIES
    COMPILE_OPTIONS "${FSLOUME_C_WARNINGS}"
)

target_sources(
    sloume-resources
    PRIVATE
    resources/rc.c
)

##################
## Main library ##
##################
add_library(
    sloume
    SHARED
)

target_compile_features(sloume PRIVATE cxx_std_20)

target_compile_options(
    sloume
    PRIVATE
    ${FSLOUME_CXX_WARNINGS}
)

target_sources(
    sloume
    PRIVATE
    game/entities/ball.cpp
    game/entities/body.cpp
    game/entities/cloudzone.cpp
    game/entities/dangerpt.cpp
    game/entities/eye.cpp
    game/entities/net.cpp
    game/entities/particlegenerator.cpp
    game/entities/shockwave.cpp
    game/entities/slime.cpp
    game/render/world_renderer.cpp
    game/tools/controls.cpp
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
    game/render_board.cpp
    game/sloume_application.cpp
    game/sloume_game.cpp
)

target_link_libraries(
    sloume
    PUBLIC
    SFML::Graphics
    sloume-config
    sloume-resources
)

################
## Final game ##
################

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

###################
## Test binaries ##
###################

add_executable(
    test
    tests/all_tests.cpp
    tests/headless.cpp
    tests/replay.cpp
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

#########################
## Special android lib ##
#########################

if (DEFINED CMAKE_ANDROID_NDK)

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