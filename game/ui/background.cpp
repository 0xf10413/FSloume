#include "background.h"
#include "config.h"
#include "rc_manager.h"

Background::Background()
    : m_sprite(ResourceManager::getTexture("background")),
      m_clouds(sf::FloatRect({0, static_cast<float>(CG::HEIGHT / 5)},
                             {static_cast<float>(CG::WIDTH),
                              static_cast<float>(CG::HEIGHT / 5)}),
               CG::NB_MAX_CLOUDS) {}

void Background::animate(float dt) { m_clouds.animate(dt); }

void Background::draw(sf::RenderTexture &w) const {
  w.draw(m_sprite);
  m_clouds.draw(w);
}
