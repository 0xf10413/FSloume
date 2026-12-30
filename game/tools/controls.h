#pragma once

#include "sim/command.h"
#include "tools/input.h"
#include <array>

/// Reads the command of a player.
/// Keyboard: WASD for the left player, arrows for the right one.
/// Android: only the left player can play. Touch the bottom of the screen to
/// move, the top to jump, and right under the slime to go down.
/// @param slime Current position of the player's slime
Command readCommand(const Input &input, bool left_player, sf::Vector2f slime);

/// Command of each finger: at most one direction, or none if it is ignored
using FingerCommands = std::array<Command, CG::NB_MAX_FINGERS>;

/// Android: tells which finger asks for what. Together, they make the command
/// of the player.
/// @param slime Current position of the player's slime
FingerCommands readFingerCommands(const Input &input, sf::Vector2f slime);
