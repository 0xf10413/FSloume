#include "sim/shockwave.h"
#include "config.h"
#include "sim/geometry.h"
#include <algorithm>

Shockwave::Shockwave(bool isLeft) : m_isLeft(isLeft) {}

void Shockwave::setPosition(float x, float y) {
  m_x = x;
  m_y = y;
  m_vx = (m_isLeft ? 1 : -1) * CG::SHOCKWAVE_SPEED;
}

float Shockwave::distanceFromBack(float x) const {
  return CG::SHOCKWAVE_WIDTH / 2.f + (m_isLeft ? x - m_x : m_x - x);
}

float Shockwave::getHeight(float distance) {
  return CG::SHOCKWAVE_HEIGHT * pow2(distance / CG::SHOCKWAVE_WIDTH);
}

bool Shockwave::touchesDisc(sf::Vector2f center, float radius) const {
  const float distance = distanceFromBack(center.x);
  const float height = m_y - center.y;
  // Look for a point of the shockwave inside the disc, one column per pixel
  for (int i = 0; i <= CG::SHOCKWAVE_WIDTH; ++i) {
    const float nearest = std::min(height, getHeight(i));
    if (pow2(distance - i) + pow2(height - nearest) < pow2(radius))
      return true;
  }
  return false;
}

bool Shockwave::touchesFlatSide(sf::Vector2f middle, float width) const {
  const float distance = distanceFromBack(middle.x);
  const float back = distance - width / 2, front = distance + width / 2;
  if (front <= 0 || back >= CG::SHOCKWAVE_WIDTH)
    return false;
  // The shockwave is the highest at the front
  const float highest = getHeight(std::min<float>(front, CG::SHOCKWAVE_WIDTH));
  return m_y - middle.y < highest;
}

sf::Vector2f Shockwave::getPosition() const { return {m_x, m_y}; }

bool Shockwave::isLeft() const { return m_isLeft; }

void Shockwave::move(float dt) {
  m_vx += (m_isLeft ? 1 : -1) * CG::SHOCKWAVE_ACCELERATION * dt;
  m_x += m_vx * dt;
  m_y += m_vy * dt;
}
