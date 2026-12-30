#pragma once

#include "render/cloudzone.h"
#include <SFML/Graphics.hpp>

class Background {
private:
  sf::Sprite m_sprite;
  CloudZone m_clouds;

public:
  Background();
  void animate(float dt);
  void draw(sf::RenderTexture &w) const;
};
