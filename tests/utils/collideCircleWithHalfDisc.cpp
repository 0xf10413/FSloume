#include "sim/geometry.h"
#include <catch2/catch_all.hpp>
#include <cmath>

namespace {
/* Half-disc at the origin, flat side down. y points down. */
const sf::Vector2f C(0, 0);
const float R = 50;
const float r = 10;

std::optional<Contact> collide(sf::Vector2f ball, sf::Vector2f ballSpeed,
                               sf::Vector2f slimeSpeed = {0, 0}) {
  return collideCircleWithHalfDisc(C, R, slimeSpeed, ball, r, ballSpeed, 1);
}

void checkContact(const std::optional<Contact> &contact, float t,
                  sf::Vector2f normal) {
  REQUIRE(contact.has_value());
  CHECK(contact->t == Catch::Approx(t).margin(1e-4));
  CHECK(contact->normal.x == Catch::Approx(normal.x).margin(1e-4));
  CHECK(contact->normal.y == Catch::Approx(normal.y).margin(1e-4));
}
} // namespace

TEST_CASE("Collision with the round top of a half-disc",
          "[collideCircleWithHalfDisc]") {
  checkContact(collide({0, -100}, {0, 80}), .5, {0, -1});
  const float d = 100 * std::sqrt(.5f);
  checkContact(collide({d, -d}, {-d, d}), .4, {d / 100, -d / 100});
  // Sideways, at the height of the flat side
  checkContact(collide({100, 0}, {-80, 0}), .5, {1, 0});
}

TEST_CASE("Collision with the flat side of a half-disc",
          "[collideCircleWithHalfDisc]") {
  SECTION("Going up") {
    checkContact(collide({0, 50}, {0, -80}), .5, {0, 1});
    checkContact(collide({20, 50}, {40, -80}), .5, {0, 1});
  }
  SECTION("Hit by a falling half-disc") {
    checkContact(collide({0, 50}, {0, 0}, {0, 80}), .5, {0, 1});
    checkContact(collide({0, 50}, {0, 40}, {0, 120}), .5, {0, 1});
  }
  SECTION("Already overlapping") {
    checkContact(collide({0, 5}, {0, -80}), 0, {0, 1});
    CHECK_FALSE(collide({0, 5}, {0, 80}));          // leaves
    CHECK_FALSE(collide({0, 5}, {20, 0}));          // slides
    CHECK_FALSE(collide({45, 5}, {-5, 0}));         // slides close to a corner
    CHECK_FALSE(collide({0, 5}, {0, 80}, {0, 80})); // same speed
  }
}

TEST_CASE("Collision with a corner of a half-disc",
          "[collideCircleWithHalfDisc]") {
  for (const float side : {-1.f, 1.f}) {
    // Touches when the centre is 8 px beside the corner and 6 px below
    checkContact(collide({side * 58, 46}, {0, -80}), .5, {side * .8f, .6f});
    checkContact(collide({side * 98, 6}, {side * -80, 0}), .5,
                 {side * .8f, .6f});
    CHECK_FALSE(collide({side * 55, 5}, {side * 80, 80})); // leaves
  }
}

TEST_CASE("Below a half-disc, there is no invisible lower half",
          "[collideCircleWithHalfDisc]") {
  CHECK_FALSE(collide({0, 30}, {0, 0}));
  CHECK_FALSE(collide({0, 100}, {0, -80}));
  CHECK_FALSE(collide({-50, 15}, {100, 0}));  // passes just below
  CHECK_FALSE(collide({40, 20}, {40, 40}));   // leaves
  CHECK_FALSE(collide({100, 11}, {-100, 0})); // passes just below a corner
}

TEST_CASE("A ball that overlaps a half-disc", "[uncrushCircleFromHalfDisc]") {
  const auto uncrush = [](sf::Vector2f ball, sf::Vector2f speed) {
    return uncrushCircleFromHalfDisc(C, R, ball, r, speed);
  };
  // Above the flat side: sent away from the position, at the same speed
  CHECK(uncrush({0, -40}, {30, 40}) == sf::Vector2f(0, -50));
  CHECK(uncrush({40, 0}, {30, 40}) == sf::Vector2f(50, 0));
  CHECK(uncrush(C, {30, 40}) == sf::Vector2f(0, -50));
  // Elsewhere: left alone
  CHECK(uncrush({0, -70}, {30, 40}) == sf::Vector2f(30, 40));
  CHECK(uncrush({0, 5}, {30, 40}) == sf::Vector2f(30, 40));
  CHECK(uncrush({0, 40}, {30, 40}) == sf::Vector2f(30, 40));
}
