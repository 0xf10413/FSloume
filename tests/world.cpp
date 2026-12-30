#include "sim/world.h"
#include "config.h"
#include "sim/geometry.h"
#include <catch2/catch_all.hpp>

namespace {
const float dt = 1.f / 60;
} // namespace

TEST_CASE("The ball bounces on the flat side of a slime in the air",
          "[world]") {
  Config::init();
  World::Settings settings;
  settings.endless = true;
  World world(settings);

  // The slime steps aside, lets the ball bounce on the ground, then jumps over
  // it
  for (int frame = 0; frame < 180 && world.getHits().empty(); ++frame)
    world.update(
        {.left = frame < 35, .right = frame >= 120, .up = frame == 120}, {},
        dt);

  REQUIRE(world.getHits().size() == 1);
  CHECK(world.getHits()[0].normal == sf::Vector2f(0, 1));
  CHECK(world.getBall().getSpeed().y > 0);
}

TEST_CASE("An AI waits for a ball that falls on its slime", "[world]") {
  Config::init();
  World::Settings settings;
  settings.leftAI = AI::NORMAL;
  settings.rightAI = AI::NORMAL;
  for (const auto serve : {World::Serve::LEFT, World::Serve::RIGHT}) {
    World world(settings, serve);
    world.update({}, {}, dt);
    const bool isLeft = serve == World::Serve::LEFT;
    const Slime &slime = isLeft ? world.getLeftSlime() : world.getRightSlime();
    CHECK(slime.getSpeed().x == 0);
  }
}

TEST_CASE("A slime that falls on the ball does not catch up with it",
          "[world]") {
  // The slowing alone would leave the ball slower than the slime
  for (const float speed : {10.f, 90.f, 99.f}) {
    CAPTURE(speed);
    const sf::Vector2f slime(0, 100);
    const sf::Vector2f w = bounceOnHalfDisc({30, speed}, slime, {0, 1}, .8f);
    CHECK(w.y >= slime.y);
  }
}
