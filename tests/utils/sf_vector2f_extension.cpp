#include "../../game/tools/utils.h"
#include <SFML/System/Vector2.hpp>
#include <catch2/catch_all.hpp>

TEST_CASE("sf::Vector2f extension", "[sf_vector2f_extension]") {

  SECTION("ostream compatibility") {
    sf::Vector2f u(1.f, 2.f);
    std::ostringstream oss;
    oss << u;
    REQUIRE(oss.str() == "(1, 2)");
  }
}
