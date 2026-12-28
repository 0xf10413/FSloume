#include "sim/shockwave.h"
#include "config.h"

Shockwave::Shockwave(bool isLeft) : m_isLeft(isLeft) {}

void Shockwave::setPosition(float x, float y) {
  m_x = x;
  m_y = y;
  m_vx = (m_isLeft ? 1 : -1) * CG::SHOCKWAVE_SPEED;
}

sf::Vector2f Shockwave::getPosition() const { return {m_x, m_y}; }

bool Shockwave::isLeft() const { return m_isLeft; }

void Shockwave::move(float dt) {
  m_vx += (m_isLeft ? 1 : -1) * CG::SHOCKWAVE_ACCELERATION * dt;
  m_x += m_vx * dt;
  m_y += m_vy * dt;
}
