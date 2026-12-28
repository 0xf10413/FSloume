#pragma once

#include <SFML/Graphics.hpp>
#include <memory>

/* Shows where a finger touches the screen, on Android */
class TouchTarget {
private:
  std::shared_ptr<sf::Texture> m_texture;
  sf::Sprite m_sprite;
  bool m_visible;

public:
  TouchTarget();
  void draw(sf::RenderTexture &w) const;
  void hide();
  void setPosition(float x, float y);
};
