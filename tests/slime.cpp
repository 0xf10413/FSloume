#include "sim/slime.h"
#include "config.h"
#include "sim/ai.h"
#include <algorithm>
#include <catch2/catch_all.hpp>

namespace {
const float dt = 1.f / 60;

Slime slimeOnGround() {
  Slime slime(true);
  slime.clampTo(sf::FloatRect({0, 0}, sf::Vector2f(CG::WIDTH / 2, CG::HEIGHT)));
  slime.setX(CG::SLIME_WIDTH);
  slime.setY(CG::HEIGHT + 1); // lands during the step
  slime.move(dt);
  return slime;
}
} // namespace

TEST_CASE("An AI dives once per fast landing", "[slime]") {
  Config::init();
  Slime slime = slimeOnGround();
  Ball ball; // too far to make the AI jump
  ball.setX(CG::WIDTH);
  ball.setY(0);
  const Shockwave shockwave(false); // not started
  const sf::Vector2f farDanger(CG::WIDTH / 2, CG::HEIGHT);
  AI ai(AI::NORMAL);

  slime.prepareMove({.up = true});
  for (int i = 0; i < 25; ++i)
    slime.move(dt);

  float speed = 0;
  for (int i = 0; i < 60 && !slime.getOnGround(); ++i) {
    ai.interact(slime, ball, farDanger, false, shockwave);
    speed = std::max(speed, slime.getSpeed().y);
    slime.move(dt);
  }
  CHECK(slime.getOnGround());
  CHECK(speed >= 2 * CG::SLIME_JUMP_SPEED);
  // Only gravity is added, during less than half a second
  CHECK(speed < 2 * CG::SLIME_JUMP_SPEED + CG::GRAVITY / 2);
}

TEST_CASE("A ground pound ends with a dive at a constant speed", "[slime]") {
  Config::init();
  Slime slime = slimeOnGround();
  float speed = 0;
  for (int i = 0; i < 180 && !slime.fetchShockwave(); ++i) {
    // Double jump, then down and up
    slime.prepareMove({.up = i != 40, .down = i == 40});
    speed = std::max(speed, slime.getSpeed().y);
    slime.move(dt);
  }
  CHECK(slime.getOnGround());
  CHECK(speed == CG::SLIME_GROUND_POUND_SPEED);
}

TEST_CASE("An AI does not cancel its ground pound", "[slime]") {
  Config::init();
  Slime slime = slimeOnGround();
  Ball ball; // too far to make the AI jump
  ball.setX(CG::WIDTH);
  ball.setY(0);
  const Shockwave shockwave(false); // not started
  const sf::Vector2f farDanger(CG::WIDTH / 2, CG::HEIGHT);
  AI ai(AI::HARD);

  // Double jump, then down and up
  for (int i = 0; i < 41; ++i) {
    slime.prepareMove({.up = i != 40, .down = i == 40});
    slime.move(dt);
  }
  slime.prepareMove({.up = true});
  REQUIRE(slime.getSpeed().y < 0); // the hop
  const float startY = slime.getPosition().y;

  // The ball is now about to fall far from the slime
  bool hasDived = false;
  for (int i = 0; i < 180 && !slime.getOnGround(); ++i) {
    const float speedY = slime.getSpeed().y;
    ai.interact(slime, ball, farDanger, false, shockwave);
    if (slime.getSpeed().y == CG::SLIME_GROUND_POUND_SPEED)
      hasDived = true;
    else
      CHECK(slime.getSpeed().y == speedY);
    // Like a player, it can only move left or right during the hop
    if (slime.getPosition().y < startY)
      CHECK(slime.getSpeed().x > 0);
    else
      CHECK(slime.getSpeed().x == 0);
    slime.move(dt);
  }
  CHECK(hasDived);
  CHECK(slime.fetchShockwave());
}

TEST_CASE("An AI that hits the ball next does not move away", "[slime]") {
  Config::init();
  Slime slime = slimeOnGround();
  Ball ball; // right above the slime, too high to make the AI jump
  ball.setX(slime.getPosition().x);
  ball.setY(0);
  const Shockwave shockwave(false); // not started
  const sf::Vector2f noDanger(-100, -100);
  AI ai(AI::NORMAL);

  ai.interact(slime, ball, noDanger, true, shockwave);
  CHECK(slime.getSpeed().x == 0);
  ai.interact(slime, ball, noDanger, false, shockwave);
  CHECK(slime.getSpeed().x == -CG::SLIME_HORIZONTAL_SPEED);
}

TEST_CASE("An AI that hits the ball next does not dash", "[slime]") {
  Config::init();
  Slime slime = slimeOnGround();
  Ball ball; // too far to make the AI jump
  ball.setX(CG::WIDTH);
  ball.setY(0);
  const Shockwave shockwave(false); // not started
  const sf::Vector2f farDanger(CG::WIDTH / 2, CG::HEIGHT);
  AI ai(AI::NORMAL);

  ai.interact(slime, ball, farDanger, true, shockwave);
  CHECK(slime.getSpeed().x == CG::SLIME_HORIZONTAL_SPEED);
  ai.interact(slime, ball, farDanger, false, shockwave);
  CHECK(slime.getSpeed().x == 2 * CG::SLIME_HORIZONTAL_SPEED);
}
