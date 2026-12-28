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
      {5, 20, &Command::right},    {10, 15, &Command::up},
      {30, 45, &Command::left},    {30, 35, &Command::up},
      {85, 87, &Command::down},    {88, 91, &Command::up}, // ground pound
      {135, 175, &Command::right}, {150, 155, &Command::up},
      {170, 175, &Command::up},    {190, 230, &Command::right}};

  struct Expected {
    int frame;
    float x, y;
  };
  const std::vector<Expected> path{{0, 225.00, 320.00},   {40, 116.42, 307.29},
                                   {80, 266.62, 186.18},  {120, 621.96, 278.40},
                                   {160, 845.21, 179.03}, {200, 583.52, 126.47},
                                   {237, 628.72, 471.00}};

  Config::init();
  World::Settings settings;
  settings.rightAI = AI::EASY;
  World world(settings);
  World::State state = World::State::PLAYING;
  bool pushed_back = false; // the shockwave pushed the right slime back
  std::vector<World::GroundPoundLanding> landings;
  auto expected = path.begin();
  for (int frame = 0; frame <= path.back().frame; ++frame) {
    Command command;
    for (const Hold &hold : script)
      if (hold.from <= frame && frame < hold.to)
        command.*hold.direction = true;
    state = world.update(command, {}, 1.f / 60);
    for (const auto &landing : world.getGroundPoundLandings())
      landings.push_back(landing);
    pushed_back |= world.getRightSlime().getTheta() != sf::degrees(0);
    if (frame == expected->frame) {
      const sf::Vector2f ball = world.getBall().getPosition();
      CAPTURE(frame);
      // Rounding depends on the compiler, and bounces amplify it
      CHECK(ball.x == Catch::Approx(expected->x).margin(1));
      CHECK(ball.y == Catch::Approx(expected->y).margin(1));
      ++expected;
    }
  }
  CHECK(pushed_back);
  REQUIRE(landings.size() == 1);
  CHECK(landings[0].isLeft);
  CHECK(landings[0].position.y == CG::HEIGHT);
  CHECK(state == World::State::RIGHT_LOST);
}
