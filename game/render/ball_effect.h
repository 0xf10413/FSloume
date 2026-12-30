#pragma once

#include "sim/ball.h"
#include <SFML/Graphics.hpp>

/// Deformation of the ball. It only reads the ball, which still bounces as a
/// disc.
class BallEffect {
private:
  sf::Vector2f m_speed;      // Speed of the ball at the previous call
  sf::Vector2f m_bounce;     // Direction of the last bounce
  float m_squash, m_stretch; // From 0 to 1

public:
  BallEffect();
  void animate(const Ball &ball, float dt);

  /// How to deform the ball
  sf::Transform getTransform(const Ball &ball) const;
};
