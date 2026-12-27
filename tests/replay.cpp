#include "board.h"
#include "config.h"
#include <catch2/catch_all.hpp>

/* Safety net for the refactoring: plays a scripted point against the AI, and
 * checks that the ball still follows the same path. */
TEST_CASE("Replay of a point", "[replay]") {
  using Key = sf::Keyboard::Key;
  struct KeyHold {
    int from, to;
    Key key;
  };
  const std::vector<KeyHold> script{{5, 25, Key::A},    {40, 75, Key::D},
                                    {45, 50, Key::W},   {90, 130, Key::A},
                                    {110, 140, Key::W}, {150, 200, Key::D},
                                    {160, 163, Key::W}, {165, 190, Key::W},
                                    {230, 260, Key::A}, {240, 245, Key::W}};

  struct Expected {
    int frame;
    float x, y;
  };
  const std::vector<Expected> path{
      {0, 225.00, 240.00},   {40, 225.00, 349.33},  {80, 462.09, 175.33},
      {120, 768.01, 70.47},  {160, 732.69, 178.94}, {200, 549.59, 352.94},
      {240, 785.70, 296.83}, {280, 558.07, 430.87}, {320, 745.54, 337.77},
      {360, 786.46, 404.62}, {400, 687.41, 204.39}, {440, 385.80, 217.50},
      {480, 84.19, 443.94},  {484, 54.03, 471.00}};

  Config();
  Board board;
  Input input;
  auto expected = path.begin();
  for (int frame = 0; frame <= path.back().frame; ++frame) {
    for (const KeyHold &hold : script) {
      if (hold.from == frame)
        input.process(sf::Event::KeyPressed{.code = hold.key});
      if (hold.to == frame)
        input.process(sf::Event::KeyReleased{.code = hold.key});
    }
    const Board::GameState state = board.update(input, 1.f / 60);
    if (frame == expected->frame) {
      CAPTURE(frame);
      // Rounding depends on the compiler, and bounces amplify it
      CHECK(state.ballPosition.x == Catch::Approx(expected->x).margin(1));
      CHECK(state.ballPosition.y == Catch::Approx(expected->y).margin(1));
      ++expected;
    }
  }
}
