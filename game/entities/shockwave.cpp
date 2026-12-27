#include "entities/shockwave.h"
#include "config.h"

ShockWave::ShockWave(bool goingRight) : m_going_right(goingRight) {}

void ShockWave::setPosition(float x, float y) {
  m_x = x;
  m_y = y;
  m_vx = (m_going_right ? 1 : -1) * CG::SHOCKWAVE_SPEED;
}

sf::Vector2f ShockWave::getPosition() const { return {m_x, m_y}; }

bool ShockWave::isGoingRight() const { return m_going_right; }

void ShockWave::move(float dt) {
  m_vx += (m_going_right ? 1 : -1) * CG::SHOCKWAVE_ACCELERATION * dt;
  m_x += m_vx * dt;
  m_y += m_vy * dt;
}
