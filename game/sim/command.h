#pragma once

/// What a player or a bot asks their slime to do. Opposite directions cancel
/// each other.
struct Command {
  bool left = false, right = false, up = false, down = false;
};
