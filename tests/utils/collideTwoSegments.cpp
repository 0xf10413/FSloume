#include "sim/geometry.h"
#include <catch2/catch_all.hpp>

typedef sf::Vector2f Pt;
typedef sf::Vector2f SegPair[4];

TEST_CASE("Collision between segments", "[collideTwoSegments]") {
  sf::Vector2f A, B, C, D;
  SECTION("Parallel segments") {
    SegPair segPairs[] = {
        {Pt(0, 0), Pt(1, 0), Pt(0, 1), Pt(1, 1)},
        {Pt(0, 0), Pt(100, 0), Pt(.5f, 1), Pt(.6f, 1)},
        {Pt(0, 0), Pt(1, 0), Pt(5, 1), Pt(600, 1)},
        {Pt(0, 0), Pt(0, 1), Pt(-.1f, 1), Pt(-.1f, 2)},
    };

    for (const SegPair &s : segPairs) {
      A = s[0];
      B = s[1];
      C = s[2];
      D = s[3];
      INFO("A : " << A.x << ", " << A.y);
      INFO("B : " << B.x << ", " << B.y);
      INFO("C : " << C.x << ", " << C.y);
      INFO("D : " << D.x << ", " << D.y);

      CHECK_FALSE(collideTwoSegments(A, B, C, D));
    }
  }

  SECTION("Segments with a common point") {
    SegPair segPairs[] = {
        {Pt(0, 0), Pt(1, 0), Pt(0, 0), Pt(1, 1)},
        {Pt(0, 0), Pt(100, 0), Pt(100, 0), Pt(.6f, 1)},
    };

    for (const SegPair &s : segPairs) {
      A = s[0];
      B = s[1];
      C = s[2];
      D = s[3];
      INFO("A : " << A.x << ", " << A.y);
      INFO("B : " << B.x << ", " << B.y);
      INFO("C : " << C.x << ", " << C.y);
      INFO("D : " << D.x << ", " << D.y);

      CHECK(collideTwoSegments(A, B, C, D));
    }
  }

  SECTION("Orthogonal segments") {
    SegPair segPairs[] = {
        {Pt(0, 0), Pt(1, 0), Pt(.5, -1), Pt(.5, 1)},
        {Pt(0, 0), Pt(1, 1), Pt(0, 1), Pt(1, 0)},
    };

    for (const SegPair &s : segPairs) {
      A = s[0];
      B = s[1];
      C = s[2];
      D = s[3];
      INFO("A : " << A.x << ", " << A.y);
      INFO("B : " << B.x << ", " << B.y);
      INFO("C : " << C.x << ", " << C.y);
      INFO("D : " << D.x << ", " << D.y);

      CHECK(collideTwoSegments(A, B, C, D));
    }
  }

  SECTION("Arbitrary non-intersecting segments") {
    SegPair segPairs[] = {
        {Pt(0, 0), Pt(1, 4), Pt(5, -1), Pt(-1, 10)},
        {Pt(-10, 1), Pt(5, -10), Pt(-5, 1), Pt(3, 100)},
    };

    for (const SegPair &s : segPairs) {
      A = s[0];
      B = s[1];
      C = s[2];
      D = s[3];
      INFO("A : " << A.x << ", " << A.y);
      INFO("B : " << B.x << ", " << B.y);
      INFO("C : " << C.x << ", " << C.y);
      INFO("D : " << D.x << ", " << D.y);

      CHECK_FALSE(collideTwoSegments(A, B, C, D));
    }
  }
}
