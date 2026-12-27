#pragma once

#include <SFML/System/Angle.hpp>
#include <array>

/// Physical state of an entity: position and speed, without any graphics.
class Body {
private:
  std::array<float, 7> m_saved_state;

protected:
  /* Positions et vitesses du centre d'inertie */
  float m_x, m_y;
  float m_vx, m_vy;
  /* Angle de rotation et vitesse de rotation */
  sf::Angle m_theta;
  float m_omega; // unit ??

  bool m_onGround; // Est au sol ?

public:
  Body();
  virtual ~Body() = default;
  virtual void reinit(); // Réinitialise la position et la vitesse
  bool getOnGround() const;

  virtual void
  pushState(); // Sauvegarde l'état actuelle de la position et de la vitesse
  virtual void
  popState(); // Restore l'état précédent de la position et de la vitesse
};
