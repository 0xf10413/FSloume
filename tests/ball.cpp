#include "sim/ball.h"
#include "config.h"
#include <catch2/catch_all.hpp>

namespace {
const float dt = 1.f / 60;

// Ball just under the ceiling, going up
Ball ballAtCeiling(float speed) {
  Ball ball;
  ball.clampTo(sf::FloatRect({0, 0}, sf::Vector2f(CG::WIDTH, CG::HEIGHT)));
  ball.setX(CG::WIDTH / 4);
  ball.setY(CG::BALL_RADIUS + .01);
  ball.setSpeed({0, -speed});
  return ball;
}
} // namespace

TEST_CASE("The ball bounces on the ceiling", "[ball]") {
  Config::init();
  Ball ball = ballAtCeiling(500);
  ball.move(dt);
  CHECK(ball.getPosition().y == CG::BALL_RADIUS);
  CHECK(ball.getSpeed().y == Catch::Approx(500 - CG::GRAVITY * dt));
}

TEST_CASE("A slow ball does not stick to the ceiling", "[ball]") {
  Config::init();
  // Gravity turns the ball downwards during the step that reaches the ceiling
  Ball ball = ballAtCeiling(CG::GRAVITY * dt / 2);
  for (int i = 0; i < 60; ++i)
    ball.move(dt);
  // Free fall during about one second
  CHECK(ball.getPosition().y > CG::BALL_RADIUS + CG::GRAVITY / 3);
}
