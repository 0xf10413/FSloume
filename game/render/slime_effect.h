#pragma once

#include "sim/slime.h"
#include <SFML/Graphics.hpp>
#include <random>
#include <vector>

/// Wind lines, air ring and deformation of a slime. It only reads the slime:
/// the ball still bounces on the regular shape.
class SlimeEffect : public sf::Drawable {
private:
  struct WindLine {
    sf::Vector2f start, end;
    sf::Vector2f startSide, endSide; // From the middle to the side of each end
    float lifetime;                  // Seconds
  };

  sf::Vector2f m_position;        // Position of the slime at the previous call
  bool m_diving, m_doubleJumping; // Was it, at the previous call?
  float m_height;                 // Compared to the regular height
  float m_lean; // Horizontal shift of a point, per pixel of height
  std::vector<WindLine> m_windLines;
  float m_distance; // Moved since the last wind line (px)
  sf::Vector2f m_ringPosition;
  float m_ringLifetime; // Seconds
  std::mt19937 m_mt;

  void addWindLine(sf::Vector2f position, sf::Vector2f forward);
  virtual void draw(sf::RenderTarget &target, sf::RenderStates states) const;

public:
  SlimeEffect();
  void animate(const Slime &slime, float dt);

  /// How to deform the slime
  sf::Transform getTransform() const;
};
