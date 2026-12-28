#pragma once

#include <SFML/Graphics/Rect.hpp>

class Net {
private:
  sf::Vector2f m_position; // Center of the net

public:
  void setPosition(float x, float y);
  sf::FloatRect getBox() const;
};
