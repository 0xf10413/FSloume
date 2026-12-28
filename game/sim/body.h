#pragma once

#include <SFML/System/Angle.hpp>
#include <array>

/// Physical state of an entity: position and speed, without any graphics.
class Body {
private:
  std::array<float, 6> m_saved_state;

protected:
  /* Position and speed of the center of mass */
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
