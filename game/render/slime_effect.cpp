#include "render/slime_effect.h"
#include "config.h"
#include <cmath>

SlimeEffect::SlimeEffect()
    : m_position(), m_diving(false), m_height(1), m_lean(0) {}

void SlimeEffect::animate(const Slime &slime, float dt) {
  const sf::Vector2f speed = slime.getSpeed();
  const sf::Vector2f moved = slime.getPosition() - m_position;
  m_position = slime.getPosition();

  // Without diving, a slime never falls that fast. A slime that is blocked, or
  // whose point is over, keeps its speed but does not move.
  const bool diving = speed.y >= 2 * CG::SLIME_JUMP_SPEED && moved.y > 0;
  const bool dashing =
      !diving && std::abs(speed.x) > CG::SLIME_HORIZONTAL_SPEED && moved.x != 0;

  /* Stretched vertically by a dive, and forward by a dash */
  float height = 1, lean = 0;
  if (diving)
    height += CG::SLIME_MAX_DEFORMATION;
  if (dashing) {
    height -= CG::SLIME_MAX_DEFORMATION / 2;
    lean = std::copysign(CG::SLIME_MAX_DEFORMATION, speed.x);
  }
  const float ratio = 1 - std::exp(-dt / CG::SLIME_DEFORMATION_DURATION);
  m_height += (height - m_height) * ratio;
  m_lean += (lean - m_lean) * ratio;

  /* Squashed when it lands from a dive */
  if (m_diving && slime.getOnGround())
    m_height = 1 - CG::SLIME_MAX_DEFORMATION;
  m_diving = diving;
}

sf::Transform SlimeEffect::getTransform() const {
  // The middle of the flat side does not move, and the volume does not change
  return sf::Transform()
      .translate(m_position)
      .combine({1 / std::sqrt(m_height), -m_lean, 0, 0, m_height, 0, 0, 0, 1})
      .translate(-m_position);
}
