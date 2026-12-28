#pragma once

#include "tools/unique_drawable.h"

/* A target to help debugging on Android */
class Target : public MovingEntity {
private:
  bool m_visible;

  void updateSprite();

public:
  Target();
  virtual ~Target() = default;
  virtual void draw(sf::RenderTexture &w) const override;
  void hide();
  void setPosition(float x, float y);
};
