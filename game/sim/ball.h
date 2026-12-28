#pragma once

#include "sim/body.h"
#include <SFML/Graphics/Rect.hpp>
#include <vector>

class Ball : public Body {
private:
  sf::FloatRect m_clamp;
  std::vector<sf::Vector2f> m_path; // Trajectoire prédite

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
  void extendPath(); // Ajoute la position actuelle à la trajectoire
  const std::vector<sf::Vector2f> &getPath() const;
  bool traverseGame() const; // La trajectoire change-t-elle de côté ?
};
