#pragma once

#include <SFML/System/Angle.hpp>
#include <array>

/// Physical state of an entity: position and speed, without any graphics.
class Body {
private:
  std::array<float, 6> m_saved_state;

protected:
  /* Positions et vitesses du centre d'inertie */
  float m_x, m_y;
  float m_vx, m_vy;
  sf::Angle m_theta;

  bool m_onGround; // Est au sol ?

public:
  Body();
  virtual ~Body() = default;
  bool getOnGround() const;

  virtual void
  pushState(); // Sauvegarde l'état actuelle de la position et de la vitesse
  virtual void
  popState(); // Restore l'état précédent de la position et de la vitesse
};
