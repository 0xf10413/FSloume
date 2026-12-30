#include "sim/body.h"

Body::Body()
    : m_saved_state{}, m_x(0.), m_y(0.), m_vx(0.), m_vy(0.), m_theta(),
      m_onGround(false) {}

void Body::pushState() {
  m_saved_state = {m_x, m_y, m_vx, m_vy, m_theta, m_onGround};
}

void Body::popState() {
  std::tie(m_x, m_y, m_vx, m_vy, m_theta, m_onGround) = m_saved_state;
}

bool Body::getOnGround() const { return m_onGround; }
