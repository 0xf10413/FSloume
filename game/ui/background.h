#pragma once

#include "render/cloudzone.h"
#include <SFML/Graphics.hpp>
#include <memory>

class Background {
private:
  std::shared_ptr<sf::Texture> m_texture;
  sf::Sprite m_sprite;
  CloudZone m_clouds;

public:
  Background();
  void animate(float dt);
  void draw(sf::RenderTexture &w) const;
};
