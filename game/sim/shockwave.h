#pragma once

#include "sim/body.h"
#include <SFML/System/Vector2.hpp>

class Shockwave : public Body {
private:
  bool m_isLeft;

public:
  /// @param isLeft Is it sent by the left slime? If so, it goes right.
  Shockwave(bool isLeft);
  void setPosition(float x, float y);
  void move(float dt);

  sf::Vector2f getPosition() const;
  bool isLeft() const;
};
