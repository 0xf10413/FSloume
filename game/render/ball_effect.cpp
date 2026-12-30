#include "render/ball_effect.h"
#include "config.h"
#include <algorithm>
#include <cmath>

namespace {
/// How much a speed deforms the ball, from 0 to 1
float getDeformation(sf::Vector2f speed) {
  return std::min(speed.length() / CG::BALL_DEFORMATION_SPEED, 1.f);
}

/// Scales along a direction, like a sphere that keeps its volume
void scale(sf::Transform &transform, float factor, sf::Vector2f direction,
           sf::Vector2f center) {
  transform.rotate(direction.angle(), center)
      .scale({factor, 1 / std::sqrt(factor)}, center)
      .rotate(-direction.angle(), center);
}
} // namespace

BallEffect::BallEffect()
    : m_speed(), m_bounce(0, 1), m_squash(0), m_stretch(0) {}

void BallEffect::animate(const Ball &ball, float dt) {
  const sf::Vector2f change = ball.getSpeed() - m_speed;
  m_speed = ball.getSpeed();

  /* Squashed by a bounce, which suddenly changes the speed */
  m_squash *= std::exp(-dt / CG::BALL_SQUASH_DURATION);
  if (getDeformation(change) > m_squash) {
    m_bounce = change;
    m_squash = getDeformation(change);
  }

  /* Stretched when it is fast, but less while it is squashed. The speed only
   * stays the same when the point is over. */
  const float stretch = getDeformation(m_speed);
  m_stretch = change == sf::Vector2f() ? 0 : (1 - m_squash) * stretch * stretch;
}

sf::Transform BallEffect::getTransform(const Ball &ball) const {
  sf::Transform transform;
  scale(transform, 1 - CG::BALL_MAX_DEFORMATION * m_squash, m_bounce,
        ball.getPosition());
  if (m_stretch > 0)
    scale(transform, 1 + CG::BALL_MAX_DEFORMATION * m_stretch, m_speed,
          ball.getPosition());
  return transform;
}
