#pragma once

#include "sim/body.h"
#include <SFML/System/Vector2.hpp>

class Shockwave : public Body {
private:
  bool m_isLeft;

  /// Distance from the back of the shockwave, positive towards its front
  float distanceFromBack(float x) const;

public:
  /// @param isLeft Is it sent by the left slime? If so, it goes right.
  Shockwave(bool isLeft);
  void setPosition(float x, float y);
  void move(float dt);

  /// Height of the shockwave at a distance from its back, from 0 to its width.
  /// It is both what is drawn and what touches.
  static float getHeight(float distance);

  /// Whether it touches a disc
  bool touchesDisc(sf::Vector2f center, float radius) const;
  /// Whether it touches the flat side of a slime, given its middle
  bool touchesFlatSide(sf::Vector2f middle, float width) const;

  sf::Vector2f getPosition() const;
  bool isLeft() const;
};
