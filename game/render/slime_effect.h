#pragma once

#include "sim/slime.h"
#include <SFML/Graphics.hpp>

/// Deformation of a slime. It only reads the slime: the ball still bounces on
/// the regular shape.
class SlimeEffect {
private:
  sf::Vector2f m_position; // Position of the slime at the previous call
  bool m_diving;           // Was it diving at the previous call?
  float m_height;          // Compared to the regular height
  float m_lean;            // Horizontal shift of a point, per pixel of height

public:
  SlimeEffect();
  void animate(const Slime &slime, float dt);

  /// How to deform the slime
  sf::Transform getTransform() const;
};
