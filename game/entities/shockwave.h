#pragma once

#include "entities/body.h"
#include <SFML/System/Vector2.hpp>

class ShockWave : public Body {
private:
  bool m_going_right;

public:
  ShockWave(bool goingRight);
  void setPosition(float x, float y);
  void move(float dt);

  sf::Vector2f getPosition() const;
  bool isGoingRight() const;
};
