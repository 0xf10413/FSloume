#include "target.h"
#include "config.h"
#include "rc_manager.h"

Target::Target()
    : m_texture(ResourceManager::getTexture("target")), m_sprite(*m_texture),
      m_visible(false) {}

void Target::hide() { m_visible = false; }

void Target::setPosition(float x, float y) {
  m_visible = true;
  m_sprite.setPosition(
      {x - (float)CG::TARGET_WIDTH / 2, y - (float)CG::TARGET_HEIGHT / 2});
}

void Target::draw(sf::RenderTexture &w) const {
  if (m_visible)
    w.draw(m_sprite);
}
