#include "sim/ball.h"
#include "config.h"
#include <algorithm>
#include <cmath>

void Ball::setX(float x) { m_x = x; }

void Ball::setY(float y) { m_y = y; }

void Ball::clampTo(const sf::FloatRect &clamp) { m_clamp = clamp; }

void Ball::forceBounce() { m_vy = -3 * CG::SLIME_JUMP_SPEED; }

void Ball::move(float dt) {
  /* Move according to speed */
  m_x += dt * m_vx;
  m_y += dt * m_vy;

  /* Apply gravity to speed */
  m_vy += CG::GRAVITY * dt;

  /* Contact with the walls */
  if (m_x < m_clamp.position.x + (float)CG::BALL_RADIUS) {
    m_x = m_clamp.position.x + (float)CG::BALL_RADIUS;
    m_vx = -m_vx * CG::BALL_ELASTICITY;
  }

  if (m_x > m_clamp.position.x + m_clamp.size.x - (float)CG::BALL_RADIUS) {
    m_x = m_clamp.position.x + m_clamp.size.x - (float)CG::BALL_RADIUS;
    m_vx = -m_vx * CG::BALL_ELASTICITY;
  }

  if (m_y < (float)CG::BALL_RADIUS) {
    m_y = CG::BALL_RADIUS;
    m_vy = std::abs(m_vy); // Gravity may have already turned it downwards
  }

  if (m_y > m_clamp.position.y + m_clamp.size.y -
                (float)CG::BALL_RADIUS) // Special case: contact with the ground
  {
    m_y = m_clamp.position.x + m_clamp.size.y - (float)CG::BALL_RADIUS;
    m_vy = -m_vy * CG::BALL_ELASTICITY;
    m_onGround = true;
  }
}

sf::Vector2f Ball::getPosition() const { return {m_x, m_y}; }

sf::Vector2f Ball::getSpeed() const { return {m_vx, m_vy}; }

void Ball::setSpeed(const sf::Vector2f &v) {
  m_vx = v.x;
  m_vy = v.y;
}

void Ball::clearPath() { m_path.clear(); }

void Ball::extendPath() { m_path.push_back(getPosition()); }

const std::vector<sf::Vector2f> &Ball::getPath() const { return m_path; }

bool Ball::changesSide() const {
  if (m_path.empty())
    return false;
  const float middle = CG::WIDTH / 2;
  const bool at_left = m_path.front().x <= middle;
  return std::any_of(m_path.begin(), m_path.end(), [=](sf::Vector2f p) {
    return at_left ? p.x > middle : p.x < middle;
  });
}
