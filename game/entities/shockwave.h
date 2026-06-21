#pragma once

#include "entities/particlegenerator.h"
#include "tools/unique_drawable.h"
#include <SFML/Graphics.hpp>

class ShockWave : public MovingEntity {
private:
  bool m_going_right;
  virtual void updateSprite() override;

public:
  ShockWave(bool goingRight);
  void setX(float x);
  void setY(float y);
  void setPosition(float x, float y);
  void move(float dt);

  sf::Vector2f getPosition() const;
  virtual void draw(sf::RenderTexture &w) const override;
};
