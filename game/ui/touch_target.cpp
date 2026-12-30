#include "touch_target.h"
#include "rc_manager.h"

TouchTarget::TouchTarget()
    : m_texture(ResourceManager::getTexture("touch_target_ring")),
      m_sprite(*m_texture), m_visible(false) {
  m_sprite.setOrigin(m_sprite.getLocalBounds().getCenter());
}

void TouchTarget::hide() { m_visible = false; }

void TouchTarget::setPosition(float x, float y) {
  m_visible = true;
  m_sprite.setPosition({x, y});
}

void TouchTarget::draw(sf::RenderTexture &w) const {
  if (m_visible)
    w.draw(m_sprite);
}
