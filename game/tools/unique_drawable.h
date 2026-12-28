#pragma once

#include <SFML/Graphics.hpp>
#include <memory>

/**
 * A frequently used class. Combines a sprite, a texture and an image.
 * Inherits from sf::Sprite so that it can be drawn directly
 */
class UniqueDrawable {
protected:
  std::shared_ptr<sf::Texture> m_texture;
  sf::Sprite m_sprite;

public:
  UniqueDrawable();
  virtual ~UniqueDrawable() = default;
  virtual void draw(sf::RenderTexture &) const;
};

class HeavyDrawable {
protected:
  sf::Image m_image;
  sf::Texture m_texture;
  sf::Sprite m_sprite;

public:
  HeavyDrawable();
  virtual ~HeavyDrawable() = default;
  virtual void draw(sf::RenderTexture &) const;
};

class MovingEntity : public UniqueDrawable {
protected:
  float m_x = 0, m_y = 0;
};

class HeavyMovingEntity : public HeavyDrawable {
protected:
  float m_x = 0, m_y = 0;
};
