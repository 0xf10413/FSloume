#include "sim/geometry.h"
#include <catch2/catch_all.hpp>
#include <limits>

typedef sf::Vector2f Pt;
typedef sf::Vector2f Triangle[3];

TEST_CASE("Positively/negatively oriented triangles", "[isTrianglePositive]") {
  Pt A, B, C;
  SECTION("Ordinary triangles") {
    SECTION("Simple right triangles") {
      Triangle triangles[] = {
          {{0, 0}, {1, 0}, {1, 1}},
          {{0, 0}, {1, 1}, {0, 1}},
          {{0, -1}, {0, 0}, {-1, 0}},
      };

      for (const Triangle &t : triangles) {
        A = t[0];
        B = t[1];
        C = t[2];
        INFO("A : " << A.x << ", " << A.y);
        INFO("B : " << B.x << ", " << B.y);
        INFO("C : " << C.x << ", " << C.y);

        CHECK(isTrianglePositive(A, B, C));
        CHECK(isTrianglePositive(B, C, A));
        CHECK(isTrianglePositive(C, A, B));

        CHECK_FALSE(isTrianglePositive(A, C, B));
        CHECK_FALSE(isTrianglePositive(C, B, A));
        CHECK_FALSE(isTrianglePositive(B, A, C));
      }
    }

    SECTION("Elongated triangles") {
      Triangle triangles[] = {
          {{0, 0}, {1, 0}, {2, 1}},
          {{0, 0}, {5, -1}, {10, 5}},
          {{-1, -1}, {2, -3}, {0, 0}},
      };

      for (const Triangle &t : triangles) {
        A = t[0];
        B = t[1];
        C = t[2];
        INFO("A : " << A.x << ", " << A.y);
        INFO("B : " << B.x << ", " << B.y);
        INFO("C : " << C.x << ", " << C.y);

        CHECK(isTrianglePositive(A, B, C));
        CHECK(isTrianglePositive(B, C, A));
        CHECK(isTrianglePositive(C, A, B));

        CHECK_FALSE(isTrianglePositive(A, C, B));
        CHECK_FALSE(isTrianglePositive(C, B, A));
        CHECK_FALSE(isTrianglePositive(B, A, C));
      }
    }

    SECTION("Isosceles triangles") {
      Triangle triangles[] = {
          {{0, 0}, {1, 0}, {.5, .5}},
          {{-10, 0}, {10, 0}, {0, 5}},
          {{-1, -5}, {1, -4}, {-1, -3}},
      };

      for (const Triangle &t : triangles) {
        A = t[0];
        B = t[1];
        C = t[2];
        INFO("A : " << A.x << ", " << A.y);
        INFO("B : " << B.x << ", " << B.y);
        INFO("C : " << C.x << ", " << C.y);

        CHECK(isTrianglePositive(A, B, C));
        CHECK(isTrianglePositive(B, C, A));
        CHECK(isTrianglePositive(C, A, B));

        CHECK_FALSE(isTrianglePositive(A, C, B));
        CHECK_FALSE(isTrianglePositive(C, B, A));
        CHECK_FALSE(isTrianglePositive(B, A, C));
      }
    }
  }

  SECTION("Special triangles") {
    SECTION("Flat triangles") {
      Triangle triangles[] = {
          {{0, 0}, {1, 0}, {2, 0}},
          {{0, 0}, {1, 1}, {2, 2}},
          {{-1, -6}, {-1, -4}, {-1, -1}},
      };

      for (const Triangle &t : triangles) {
        A = t[0];
        B = t[1];
        C = t[2];
        INFO("A : " << A.x << ", " << A.y);
        INFO("B : " << B.x << ", " << B.y);
        INFO("C : " << C.x << ", " << C.y);

        CHECK(isTrianglePositive(A, B, C));
        CHECK(isTrianglePositive(B, C, A));
        CHECK(isTrianglePositive(C, A, B));

        CHECK_FALSE(isTrianglePositive(A, C, B));
        CHECK_FALSE(isTrianglePositive(C, B, A));
        CHECK_FALSE(isTrianglePositive(B, A, C));
      }
    }
  }

  SECTION("Infinite triangles") {
    float inf = std::numeric_limits<float>::infinity();
    SECTION("Triangle with one infinite vertex") {
      A = Pt(0, 0);
      B = Pt(1, 0);
      C = Pt(0, +inf);
      INFO("A : " << A.x << ", " << A.y);
      INFO("B : " << B.x << ", " << B.y);
      INFO("C : " << C.x << ", " << C.y);

      // CHECK( isTrianglePositive(A, B, C) );
      // CHECK( isTrianglePositive(B, C, A) );
      // CHECK( isTrianglePositive(C, A, B) );

      CHECK_FALSE(isTrianglePositive(A, C, B));
      CHECK_FALSE(isTrianglePositive(C, B, A));
      CHECK_FALSE(isTrianglePositive(B, A, C));
    }

    SECTION("Triangle with two infinite vertices") {
      A = Pt(0, 0);
      B = Pt(1, -inf);
      C = Pt(1, +inf);
      INFO("A : " << A.x << ", " << A.y);
      INFO("B : " << B.x << ", " << B.y);
      INFO("C : " << C.x << ", " << C.y);

      // CHECK( isTrianglePositive(A, B, C) );
      // CHECK( isTrianglePositive(B, C, A) );
      // CHECK( isTrianglePositive(C, A, B) );

      CHECK_FALSE(isTrianglePositive(A, C, B));
      CHECK_FALSE(isTrianglePositive(C, B, A));
      CHECK_FALSE(isTrianglePositive(B, A, C));
    }

    SECTION("Triangle with three infinite vertices") {
      A = Pt(-inf, -inf);
      B = Pt(+inf, -inf);
      C = Pt(+inf, +inf);
      INFO("A : " << A.x << ", " << A.y);
      INFO("B : " << B.x << ", " << B.y);
      INFO("C : " << C.x << ", " << C.y);

      // CHECK( isTrianglePositive(A, B, C) );
      // CHECK( isTrianglePositive(B, C, A) );
      // CHECK( isTrianglePositive(C, A, B) );

      CHECK_FALSE(isTrianglePositive(A, C, B));
      CHECK_FALSE(isTrianglePositive(C, B, A));
      CHECK_FALSE(isTrianglePositive(B, A, C));
    }
  }

  SECTION("Triangles with undefined edges") {
    float nan = std::numeric_limits<float>::quiet_NaN();
    SECTION("Triangle with one undefined vertex") {
      A = Pt(0, nan);
      B = Pt(1, 0);
      C = Pt(1, 1);
      INFO("A : " << A.x << ", " << A.y);
      INFO("B : " << B.x << ", " << B.y);
      INFO("C : " << C.x << ", " << C.y);

      CHECK_FALSE(isTrianglePositive(A, B, C));
      CHECK_FALSE(isTrianglePositive(B, C, A));
      CHECK_FALSE(isTrianglePositive(C, A, B));

      CHECK_FALSE(isTrianglePositive(A, C, B));
      CHECK_FALSE(isTrianglePositive(C, B, A));
      CHECK_FALSE(isTrianglePositive(B, A, C));
    }

    SECTION("Triangle with two undefined vertices") {
      A = Pt(0, nan);
      B = Pt(1, nan);
      C = Pt(1, 1);
      INFO("A : " << A.x << ", " << A.y);
      INFO("B : " << B.x << ", " << B.y);
      INFO("C : " << C.x << ", " << C.y);

      CHECK_FALSE(isTrianglePositive(A, B, C));
      CHECK_FALSE(isTrianglePositive(B, C, A));
      CHECK_FALSE(isTrianglePositive(C, A, B));

      CHECK_FALSE(isTrianglePositive(A, C, B));
      CHECK_FALSE(isTrianglePositive(C, B, A));
      CHECK_FALSE(isTrianglePositive(B, A, C));
    }

    SECTION("Triangle with three undefined vertices") {
      A = Pt(0, nan);
      B = Pt(1, nan);
      C = Pt(1, nan);
      INFO("A : " << A.x << ", " << A.y);
      INFO("B : " << B.x << ", " << B.y);
      INFO("C : " << C.x << ", " << C.y);

      CHECK_FALSE(isTrianglePositive(A, B, C));
      CHECK_FALSE(isTrianglePositive(B, C, A));
      CHECK_FALSE(isTrianglePositive(C, A, B));

      CHECK_FALSE(isTrianglePositive(A, C, B));
      CHECK_FALSE(isTrianglePositive(C, B, A));
      CHECK_FALSE(isTrianglePositive(B, A, C));
    }
  }
}
