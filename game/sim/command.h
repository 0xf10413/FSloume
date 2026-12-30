#pragma once

/// What a player or a bot asks their slime to do. Opposite directions cancel
/// each other.
struct Command {
  bool left = false, right = false, up = false, down = false;

  /// Adds what another command asks for
  Command &operator|=(const Command &other) {
    left |= other.left;
    right |= other.right;
    up |= other.up;
    down |= other.down;
    return *this;
  }
};
