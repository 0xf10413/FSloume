#include "sim/geometry.h"
#include <SFML/System/Vector3.hpp>
#include <array>
#include <catch2/catch_all.hpp>
#include <tuple>

typedef sf::Vector2f Pt; // Point
typedef sf::Vector2f Sp; // Speed
/* M, R, V, M', dt, collision expected */
typedef std::tuple<Pt, float, Sp, Pt, float, bool> TestData;

TEST_CASE("Collision between a moving circle and a fixed point",
          "[collideCircleWithPoint]") {
  Pt M, Mp;
  float R;
  Sp V;
  float dt;
  bool expect;

#define AFFECT_SYMBOLS_FROM(s)                                                 \
  M = std::get<0>(s);                                                          \
  R = std::get<1>(s);                                                          \
  V = std::get<2>(s);                                                          \
  Mp = std::get<3>(s);                                                         \
  dt = std::get<4>(s);                                                         \
  expect = std::get<5>(s);

  SECTION("No intersection") {
    TestData testData[] = {
        {Pt(0, 0), 1, Sp(1, 0), Pt(2, -2), 100, false}, // Ordinary
        {Pt(1, 0), 0, Sp(1, 0), Pt(0, -1), 100, false}, // Zero radius
        {Pt(0, 0), 1, Sp(1, 0), Pt(11, 0), 9, false},   // Too late
    };

    for (const TestData &d : testData) {
      AFFECT_SYMBOLS_FROM(d);
      INFO("M : " << M.x << ", " << M.y);
      INFO("R : " << R);
      INFO("V : " << V.x << ", " << V.y);
      INFO("M' : " << Mp.x << ", " << Mp.y);
      INFO("dt : " << dt);
      INFO("expect : " << expect);

      CHECK(collideCircleWithPoint(M, R, V, Mp, dt) == expect);
    }
  }

  SECTION("Intersection") {
    TestData testData[] = {
        {Pt(0, 0), 1, Sp(1, 1), Pt(5, 5), 100, true}, // Ordinary
        {Pt(0, 0), 0, Sp(1, 0), Pt(10, 0), 10, true}, // Zero radius
        {Pt(10, 10), 0, Sp(-1, -1), Pt(5, 5), 10,
         true}, // Diagonal (regression test)
    };

    for (const TestData &d : testData) {
      AFFECT_SYMBOLS_FROM(d);
      INFO("M : " << M.x << ", " << M.y);
      INFO("R : " << R);
      INFO("V : " << V.x << ", " << V.y);
      INFO("M' : " << Mp.x << ", " << Mp.y);
      INFO("dt : " << dt);
      INFO("expect : " << expect);

      CHECK(collideCircleWithPoint(M, R, V, Mp, dt) == expect);
    }
  }
}
