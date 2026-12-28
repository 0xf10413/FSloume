#pragma once

#include "render/cloudzone.h"
#include "render/particlegenerator.h"
#include "tools/unique_drawable.h"
#include <SFML/Graphics.hpp>

class Background : public UniqueDrawable {
private:
  CloudZone m_clouds;

public:
  Background();
  void animate(float dt);
  virtual void draw(sf::RenderTexture &w) const override;
};
