#pragma once

#include <SFML/Graphics.hpp>
#include <memory>

/* A target to help debugging on Android */
class Target {
private:
  std::shared_ptr<sf::Texture> m_texture;
  sf::Sprite m_sprite;
  bool m_visible;

public:
  Target();
  void draw(sf::RenderTexture &w) const;
  void hide();
  void setPosition(float x, float y);
};
