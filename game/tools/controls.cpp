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
  const std::vector<sf::Vector2f> touches = input.whereAreTouch();
  for (const auto &v : touches) {
    if (std::abs(v.x - slime.x) < 2.) // évite les vibrations
      continue;
    if (v.y * 2 <= CG::HEIGHT)
      command.up = true;
    else if (v.x != CG::WIDTH / 2) {
      // Le dernier doigt l'emporte
      command.left = v.x < CG::WIDTH / 2;
      command.right = !command.left;
    }
  }

  /* Si aucun saut n'a été demandé, on regarde si une annulation est demandée */
  if (!command.up)
    for (const auto &v : touches)
      if (std::abs(v.x - slime.x) <= CG::SLIME_WIDTH / 2 && v.y >= slime.y)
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
