#pragma once

#include <SFML/System/Angle.hpp>
#include <tuple>

/// Physical state of a slime, the ball or a shockwave: position and speed,
/// without any graphics.
class Body {
private:
  std::tuple<float, float, float, float, sf::Angle, bool> m_saved_state;

protected:
  /* Position and speed */
  float m_x, m_y;
  float m_vx, m_vy;
  sf::Angle m_theta;

  bool m_onGround; // Is on the ground?

public:
  Body();
  virtual ~Body() = default;
  bool getOnGround() const;

  virtual void pushState(); // Save the current position and speed
  virtual void popState();  // Restore the previous position and speed
};
