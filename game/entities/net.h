#pragma once

#include <SFML/Graphics/Rect.hpp>

class Net {
private:
  sf::Vector2f m_position; // Centre du filet

public:
  void setPosition(float x, float y);
  sf::FloatRect getBox() const;
};
