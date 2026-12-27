#pragma once

#include "entities/command.h"
#include "tools/input.h"

/// Reads the command of a player.
/// Keyboard: WASD for the left player, arrows for the right one.
/// Android: only the left player can play. Touch the bottom of the screen to
/// move, the top to jump, and right under the slime to go down.
/// @param slime Current position of the player's slime
Command readCommand(const Input &input, bool left_player, sf::Vector2f slime);
