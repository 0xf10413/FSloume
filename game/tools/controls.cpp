#include "tools/controls.h"
#include "config.h"
#include <cmath>

// Each platform uses only one of these, but both are always compiled.
namespace {

[[maybe_unused]] Command readKeyboard(const Input &input, bool left_player) {
  using Key = sf::Keyboard::Key;
  if (left_player)
    return {.left = input.isKeyDown(Key::A),
            .right = input.isKeyDown(Key::D),
            .up = input.isKeyDown(Key::W),
            .down = input.isKeyDown(Key::S)};
  return {.left = input.isKeyDown(Key::Left),
          .right = input.isKeyDown(Key::Right),
          .up = input.isKeyDown(Key::Up),
          .down = input.isKeyDown(Key::Down)};
}

[[maybe_unused]] Command readTouch(const Input &input, sf::Vector2f slime) {
  Command command;
  for (const Command &finger : readFingerCommands(input, slime)) {
    command.left |= finger.left;
    command.right |= finger.right;
    command.up |= finger.up;
    command.down |= finger.down;
  }
  return command;
}

} // namespace

FingerCommands readFingerCommands(const Input &input, sf::Vector2f slime) {
  const Input::Fingers &fingers = input.getFingers();
  FingerCommands commands{};
  bool up = false;
  Command *move = nullptr; // Command of the finger that moves the slime
  for (size_t i = 0; i < fingers.size(); ++i) {
    const auto &finger = fingers[i];
    if (!finger)
      continue;
    if (finger->y * 2 <= CG::HEIGHT)
      commands[i].up = up = true;
    else if (finger->x != CG::WIDTH / 2) {
      // The finger with the highest number wins
      if (move)
        *move = {};
      move = &commands[i];
      move->left = finger->x < CG::WIDTH / 2;
      move->right = !move->left;
    }
  }
  if (up)
    return commands;

  /* If no jump was requested, check whether a fast landing is */
  for (size_t i = 0; i < fingers.size(); ++i) {
    const auto &finger = fingers[i];
    if (finger && std::abs(finger->x - slime.x) <= CG::SLIME_WIDTH / 2 &&
        finger->y >= slime.y) {
      commands = {};
      commands[i].down = true;
      break;
    }
  }
  return commands;
}

Command readCommand(const Input &input, bool left_player,
                    [[maybe_unused]] sf::Vector2f slime) {
#ifndef F_CONFIG_ANDROID
  return readKeyboard(input, left_player);
#else
  return left_player ? readTouch(input, slime) : Command{};
#endif
}
