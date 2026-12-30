#include "tools/controls.h"
#include "config.h"
#include <cmath>

namespace {

Command readKeyboard(const Input &input, bool left_player) {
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

Command readCommand(const Input &input, bool left_player, sf::Vector2f slime) {
  Command command = readKeyboard(input, left_player);
  if (left_player)
    for (const Command &finger : readFingerCommands(input, slime))
      command |= finger;
  return command;
}
