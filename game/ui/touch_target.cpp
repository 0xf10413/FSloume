#include "touch_target.h"
#include "config.h"
#include "rc_manager.h"

TouchTarget::TouchTarget()
    : m_texture(ResourceManager::getTexture("touch_target")),
      m_sprite(*m_texture), m_visible(false) {}

void TouchTarget::hide() { m_visible = false; }

void TouchTarget::setPosition(float x, float y) {
  m_visible = true;
  m_sprite.setPosition({x - (float)CG::TOUCH_TARGET_WIDTH / 2,
                        y - (float)CG::TOUCH_TARGET_HEIGHT / 2});
}

void TouchTarget::draw(sf::RenderTexture &w) const {
  if (m_visible)
    w.draw(m_sprite);
}
