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
  const Input::Fingers &fingers = input.getFingers();
  for (const auto &finger : fingers) {
    if (!finger || std::abs(finger->x - slime.x) < CG::TOUCH_DEAD_ZONE)
      continue;
    if (finger->y * 2 <= CG::HEIGHT)
      command.up = true;
    else if (finger->x != CG::WIDTH / 2) {
      // The last finger wins
      command.left = finger->x < CG::WIDTH / 2;
      command.right = !command.left;
    }
  }

  /* If no jump was requested, check whether a fast landing is */
  if (!command.up)
    for (const auto &finger : fingers)
      if (finger && std::abs(finger->x - slime.x) <= CG::SLIME_WIDTH / 2 &&
          finger->y >= slime.y)
        return {.down = true};
  return command;
}

} // namespace

Command readCommand(const Input &input, bool left_player,
                    [[maybe_unused]] sf::Vector2f slime) {
#ifndef F_CONFIG_ANDROID
  return readKeyboard(input, left_player);
#else
  return left_player ? readTouch(input, slime) : Command{};
#endif
}
