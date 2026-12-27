#include "config.h"
#include "sim/world.h"
#include <catch2/catch_all.hpp>

/* Safety net for the refactoring: plays a scripted point against the AI, and
 * checks that the ball still follows the same path. */
TEST_CASE("Replay of a point", "[replay]") {
  struct Hold {
    int from, to;
    bool Command::*direction;
  };
  const std::vector<Hold> script{
      {5, 25, &Command::left},    {40, 75, &Command::right},
      {45, 50, &Command::up},     {90, 130, &Command::left},
      {110, 140, &Command::up},   {150, 200, &Command::right},
      {160, 163, &Command::up},   {165, 190, &Command::up},
      {230, 260, &Command::left}, {240, 245, &Command::up}};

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
  World world;
  World::State state = World::State::PLAYING;
  auto expected = path.begin();
  for (int frame = 0; frame <= path.back().frame; ++frame) {
    Command command;
    for (const Hold &hold : script)
      if (hold.from <= frame && frame < hold.to)
        command.*hold.direction = true;
    state = world.update(command, 1.f / 60);
    if (frame == expected->frame) {
      const sf::Vector2f ball = world.getBall().getPosition();
      CAPTURE(frame);
      // Rounding depends on the compiler, and bounces amplify it
      CHECK(ball.x == Catch::Approx(expected->x).margin(1));
      CHECK(ball.y == Catch::Approx(expected->y).margin(1));
      ++expected;
    }
  }
  CHECK(state == World::State::LEFT_LOST);
}
