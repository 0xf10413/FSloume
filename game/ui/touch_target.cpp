#include "touch_target.h"
#include "config.h"
#include "rc_manager.h"

TouchTarget::TouchTarget()
    : m_ringTexture(ResourceManager::getTexture("touch_target_ring")),
      m_arrowTexture(ResourceManager::getTexture("touch_target_arrow")),
      m_ring(*m_ringTexture), m_arrow(*m_arrowTexture), m_hasRing(false),
      m_hasArrow(false) {
  m_ring.setOrigin(m_ring.getLocalBounds().getCenter());
  m_arrow.setOrigin(m_arrow.getLocalBounds().getCenter());
}

void TouchTarget::update(std::optional<sf::Vector2f> finger,
                         const Command &command) {
  const sf::Vector2f direction(command.right - command.left,
                               command.down - command.up);
  m_hasRing = finger.has_value();
  m_hasArrow = m_hasRing && direction != sf::Vector2f();
  if (m_hasRing)
    m_ring.setPosition(*finger);
  if (m_hasArrow) {
    // Above the ring: the thumb hides what is below and on the sides
    m_arrow.setPosition(
        {finger->x, finger->y - 1.5f * CG::TOUCH_TARGET_RING_RADIUS});
    m_arrow.setRotation(direction.angle());
  }
}

void TouchTarget::draw(sf::RenderTexture &w) const {
  if (m_hasRing)
    w.draw(m_ring);
  if (m_hasArrow)
    w.draw(m_arrow);
}
