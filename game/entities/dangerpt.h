#pragma once

#include "tools/unique_drawable.h"

class DangerPoint : public MovingEntity
{
public:
  DangerPoint();
  virtual void updateSprite();
  void setPosition(const sf::Vector2f &v);
  sf::Vector2f getPosition();
};

