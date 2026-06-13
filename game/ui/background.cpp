/*
 * background.cpp
 * Copyright (C) 2017 flo <flo@knightknight>
 *
 * Distributed under terms of the MIT license.
 */

#include "background.h"
#include "config.h"
#include "rc_manager.h"

Background::Background()
    : m_clouds(sf::FloatRect({0, static_cast<float>(CG::HEIGHT / 5)},
                             {static_cast<float>(CG::WIDTH),
                              static_cast<float>(CG::HEIGHT / 5)}),
               CG::NB_MAX_CLOUDS) {
  m_texture = ResourceManager::getTexture("background");
  m_sprite.setTexture(*m_texture, true);
}

void Background::animate(float dt) { m_clouds.animate(dt); }

void Background::updateSprite() {
  m_sprite.setPosition({m_x - (float)CG::WIDTH, m_y - (float)CG::HEIGHT});
}

void Background::draw(sf::RenderTexture &w) const {
  w.draw(m_sprite);
  m_clouds.draw(w);
}
