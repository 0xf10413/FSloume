#include "sim/shockwave.h"
#include "config.h"
#include "sim/world.h"
#include <catch2/catch_all.hpp>

namespace {
// A point given by its distance from the back of the shockwave, and its height
sf::Vector2f at(const Shockwave &shockwave, float distance, float height) {
  const float x = distance - CG::SHOCKWAVE_WIDTH / 2.f;
  return shockwave.getPosition() +
         sf::Vector2f(shockwave.isLeft() ? x : -x, -height);
}
} // namespace

TEST_CASE("Shape of a shockwave", "[shockwave]") {
  Config::init();
  CHECK(Shockwave::getHeight(0) == 0);
  CHECK(Shockwave::getHeight(CG::SHOCKWAVE_WIDTH / 2.f) ==
        CG::SHOCKWAVE_HEIGHT / 4.f);
  CHECK(Shockwave::getHeight(CG::SHOCKWAVE_WIDTH) == CG::SHOCKWAVE_HEIGHT);
}

TEST_CASE("A shockwave only touches what is on its shape", "[shockwave]") {
  Config::init();
  const bool isLeft = GENERATE(true, false);
  CAPTURE(isLeft);
  Shockwave shockwave(isLeft);
  shockwave.setPosition(CG::WIDTH / 2, CG::HEIGHT);
  const float width = CG::SHOCKWAVE_WIDTH, height = CG::SHOCKWAVE_HEIGHT;

  SECTION("Disc") {
    const float R = CG::BALL_RADIUS;
    const auto touches = [&](float distance, float h) {
      return shockwave.touchesDisc(at(shockwave, distance, h), R);
    };
    CHECK(touches(width / 2, 0)); // Center inside
    // Front
    CHECK(touches(width + R - 1, height / 2));
    CHECK_FALSE(touches(width + R + 1, height / 2));
    CHECK(touches(width, height + R - 1));
    CHECK_FALSE(touches(width, height + R + 1));
    CHECK_FALSE(touches(width + R - 1, height + R - 1)); // Beyond the tip
    // Back: above the curve
    CHECK(touches(0, R - 1));
    CHECK_FALSE(touches(0, R + 1));
    CHECK_FALSE(touches(width / 2, height / 4 + R + 2));
  }

  SECTION("Flat side of a slime") {
    const float W = CG::SLIME_WIDTH;
    const auto touches = [&](float distance, float h) {
      return shockwave.touchesFlatSide(at(shockwave, distance, h), W);
    };
    // Ahead of the front, and behind the back
    CHECK(touches(width + W / 2 - 1, 0));
    CHECK_FALSE(touches(width + W / 2 + 1, 0));
    CHECK(touches(-W / 2 + 1, 0));
    CHECK_FALSE(touches(-W / 2 - 1, 0));
    // Over the front
    CHECK(touches(width, height - 1));
    CHECK_FALSE(touches(width, height + 1));
    // Over the first half only: the front has already passed
    CHECK(touches(width / 2 - W / 2, height / 4 - 1));
    CHECK_FALSE(touches(width / 2 - W / 2, height / 4 + 1));
  }
}

TEST_CASE("The tip of a shockwave sends the ball up", "[shockwave]") {
  Config::init();
  World::Settings settings;
  settings.endless = true;
  World world(settings, World::Serve::RIGHT);

  // The right slime steps aside, so the ball bounces on the ground. The left
  // slime does a ground pound: jump, double jump, fast landing, up.
  // The shockwave arrives when only the bottom of the ball is low enough.
  const int contact = 218;
  const auto during = [](int frame, int from, int to) {
    return from <= frame && frame < to;
  };
  const auto play = [&](int frame) {
    const Command left{.up = during(frame, 36, 41) || during(frame, 56, 61) ||
                             during(frame, 114, 117),
                       .down = during(frame, 111, 113)};
    world.update(left, {.right = frame < 60}, 1.f / 60);
  };
  for (int frame = 0; frame < contact; ++frame)
    play(frame);

  // The center of the ball is above the shockwave and ahead of it
  const sf::Vector2f ball = world.getBall().getPosition();
  const sf::Vector2f shockwave = world.getLeftShockwave().getPosition();
  REQUIRE(ball.y < shockwave.y - CG::SHOCKWAVE_HEIGHT);
  REQUIRE(ball.x > shockwave.x + CG::SHOCKWAVE_WIDTH / 2);

  play(contact);
  CHECK(world.getBall().getSpeed().y < -2 * CG::SLIME_JUMP_SPEED);
}
