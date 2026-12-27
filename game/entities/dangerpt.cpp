#include "dangerpt.h"
#include "config.h"
#include "rc_manager.h"

DangerPoint::DangerPoint() : MovingEntity() {
  m_texture = ResourceManager::getTexture("danger_pt");
  m_sprite.setTexture(*m_texture, true);
}

void DangerPoint::updateSprite() {
  m_sprite.setPosition(
      sf::Vector2f(m_x - CG::BALL_RADIUS, m_y - CG::BALL_RADIUS));
}

void DangerPoint::setPosition(const sf::Vector2f &v) {
  m_x = v.x;
  m_y = v.y;
  updateSprite();
}

sf::Vector2f DangerPoint::getPosition() { return {m_x, m_y}; }
