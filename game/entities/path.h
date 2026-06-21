#pragma once

#include "tools/unique_drawable.h"
#include <SFML/Graphics.hpp>

class Path : public UniqueDrawable {
private:
  sf::VertexArray m_pieces;
  sf::Color m_color;

public:
  Path(int length, sf::Color color);
  virtual ~Path() = default;
  virtual void draw(sf::RenderTexture &) const;
  void setPosition(int i, float x, float y);
  bool traverseGame() const;
};
