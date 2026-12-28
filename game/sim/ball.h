#pragma once

#include "sim/body.h"
#include <SFML/Graphics/Rect.hpp>
#include <vector>

class Ball : public Body {
private:
  sf::FloatRect m_clamp;
  std::vector<sf::Vector2f> m_path; // Predicted path

public:
  void setX(float x);
  void setY(float y);
  void clampTo(const sf::FloatRect &clamp);
  void move(float dt);

  sf::Vector2f getPosition() const;
  sf::Vector2f getSpeed() const;
  void setSpeed(const sf::Vector2f &);
  void forceBounce();

  void clearPath();
  void extendPath(); // Add the current position to the path
  const std::vector<sf::Vector2f> &getPath() const;
  bool changesSide() const; // Does m_path cross the middle of the court?
};
