#include "sim/body.h"

Body::Body()
    : m_saved_state{{0, 0, 0, 0, 0}}, m_x(0.), m_y(0.), m_vx(0.), m_vy(0.),
      m_theta(sf::degrees(0)), m_omega(0.), m_onGround(false) {}

void Body::reinit() {
  m_x = m_y = m_vx = m_vy = 0.;
  m_theta = sf::degrees(0);
  m_omega = 0;
  m_onGround = false;
}

void Body::pushState() {
  m_saved_state = {
      {m_x, m_y, m_vx, m_vy, m_theta.asDegrees(), m_omega, (float)m_onGround}};
}

void Body::popState() {
  m_x = m_saved_state[0];
  m_y = m_saved_state[1];
  m_vx = m_saved_state[2];
  m_vy = m_saved_state[3];
  m_theta = sf::degrees(m_saved_state[4]); // TODO: use sf::angles instead
  m_omega = m_saved_state[5];
  m_onGround = (bool)m_saved_state[6];
}

bool Body::getOnGround() const { return m_onGround; }
