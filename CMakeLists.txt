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
    GIT_TAG v3.16.1
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(Catch2)

################
## Sanitizers ##
################

option(FSLOUME_SANITIZERS "Stop at the first memory error or undefined behaviour" OFF)

# After SFML and Catch2, to leave them out
if (FSLOUME_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined -fno-sanitize-recover=undefined)
    add_link_options(-fsanitize=address,undefined)
endif()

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
    DEPENDS
    config.toml
    tools/src/tools/generate_config.py
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)

target_include_directories(
    sloume-config
    PUBLIC
    ${SLOUME_CONFIG_GENERATED_FOLDER}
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
    tools/src/tools/objectify.py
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

################
## Simulation ##
################

# The rules of the game. SFML::System is the only SFML module allowed here.
add_library(
    sloume-sim
    SHARED
)

target_compile_features(sloume-sim PRIVATE cxx_std_20)

target_compile_options(
    sloume-sim
    PRIVATE
    ${FSLOUME_CXX_WARNINGS}
)

target_sources(
    sloume-sim
    PRIVATE
    game/sim/ball.cpp
    game/sim/body.cpp
    game/sim/geometry.cpp
    game/sim/ai.cpp
    game/sim/net.cpp
    game/sim/shockwave.cpp
    game/sim/slime.cpp
    game/sim/world.cpp
)

target_link_libraries(
    sloume-sim
    PUBLIC
    SFML::System
    sloume-config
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
    game/render/ball_effect.cpp
    game/render/cloudzone.cpp
    game/render/particlegenerator.cpp
    game/render/slime_effect.cpp
    game/render/world_renderer.cpp
    game/tools/controls.cpp
    game/tools/input.cpp
    game/ui/background.cpp
    game/ui/button.cpp
    game/ui/counter.cpp
    game/ui/menu.cpp
    game/ui/touch_target.cpp
    game/rc_manager.cpp
    game/sloume_game.cpp
)

target_link_libraries(
    sloume
    PUBLIC
    SFML::Graphics
    sloume-sim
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

###########
## Tests ##
###########

# After the dependencies, to leave their own tests out
enable_testing()

add_executable(
    sloume-tests
    tests/all_tests.cpp
    tests/ball.cpp
    tests/replay.cpp
    tests/shockwave.cpp
    tests/slime.cpp
    tests/world.cpp
    tests/utils/collideCircleWithHalfDisc.cpp
    tests/utils/collideCircleWithPoint.cpp
    tests/utils/collideTwoCircles.cpp
    tests/utils/collideTwoSegments.cpp
    tests/utils/isTrianglePositive.cpp
    tests/utils/sf_vector2f_extension.cpp
)
target_compile_options(
    sloume-tests
    PRIVATE
    ${FSLOUME_CXX_WARNINGS}
)
target_link_libraries(
    sloume-tests
    PRIVATE
    sloume-sim
    Catch2::Catch2WithMain
)

# Tests of what is outside of the simulation. They are separate, so that the
# tests above cannot depend on the graphics.
add_executable(
    sloume-game-tests
    tests/resource_stream.cpp
    tests/touch.cpp
)
target_compile_options(
    sloume-game-tests
    PRIVATE
    ${FSLOUME_CXX_WARNINGS}
)
target_link_libraries(
    sloume-game-tests
    PRIVATE
    sloume
    Catch2::Catch2WithMain
)

# One CTest test per TEST_CASE. They are listed when CTest runs, not at build
# time, as Android binaries cannot run on the build machine.
list(APPEND CMAKE_MODULE_PATH ${Catch2_SOURCE_DIR}/extras)
include(Catch)
catch_discover_tests(sloume-tests DISCOVERY_MODE PRE_TEST)
catch_discover_tests(sloume-game-tests DISCOVERY_MODE PRE_TEST)

add_test(
    NAME python-tools
    COMMAND uv run --locked pytest
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/tools
)

###################
## Python module ##
###################

option(FSLOUME_PYTHON "Build the Python module of the simulation" OFF)

if (FSLOUME_PYTHON)

# Provided by uv, as the system often has an older version
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS .python-version)
file(STRINGS .python-version FSLOUME_PYTHON_VERSION LIMIT_COUNT 1)
execute_process(
    COMMAND uv python install --no-bin ${FSLOUME_PYTHON_VERSION}
    COMMAND_ERROR_IS_FATAL ANY
)
execute_process(
    COMMAND uv python find --no-project --managed-python ${FSLOUME_PYTHON_VERSION}
    OUTPUT_VARIABLE Python_EXECUTABLE
    OUTPUT_STRIP_TRAILING_WHITESPACE
    COMMAND_ERROR_IS_FATAL ANY
)
find_package(
    Python ${FSLOUME_PYTHON_VERSION}
    COMPONENTS Interpreter Development.Module Development.SABIModule
    REQUIRED
)

FetchContent_Declare(nanobind
    GIT_REPOSITORY https://github.com/wjakob/nanobind.git
    GIT_TAG v3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(nanobind)

nanobind_add_module(
    sloume_sim
    STABLE_ABI
    NB_STATIC
    NB_SUPPRESS_WARNINGS
    bot/binding.cpp
)

target_compile_options(
    sloume_sim
    PRIVATE
    ${FSLOUME_CXX_WARNINGS}
)

target_link_libraries(
    sloume_sim
    PRIVATE
    sloume-sim
)

# Only the dev group: the other dependencies of the bot are heavy
add_test(
    NAME python-module
    COMMAND uv run --locked --only-group dev pytest
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/bot
)
set_tests_properties(
    python-module
    PROPERTIES
    ENVIRONMENT "PYTHONPATH=$<TARGET_FILE_DIR:sloume_sim>"
)

# Python itself is not built with the sanitizers: load them before anything else
# (GCC only).
# It never frees some of its memory, so do not look for leaks.
if (FSLOUME_SANITIZERS)
    execute_process(
        COMMAND ${CMAKE_CXX_COMPILER} -print-file-name=libasan.so
        OUTPUT_VARIABLE FSLOUME_LIBASAN
        OUTPUT_STRIP_TRAILING_WHITESPACE
        COMMAND_ERROR_IS_FATAL ANY
    )
    set_property(
        TEST python-module
        APPEND PROPERTY
        ENVIRONMENT "LD_PRELOAD=${FSLOUME_LIBASAN}" "ASAN_OPTIONS=detect_leaks=0"
    )
endif()

endif()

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
# TODO: gcov integration?