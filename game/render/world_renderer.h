#pragma once

#include "entities/ball.h"
#include "entities/net.h"
#include <SFML/Graphics.hpp>
#include <memory>

/// Draws the entities. It only reads them: they know nothing about graphics.
class WorldRenderer {
private:
  std::shared_ptr<sf::Texture> m_ballTexture, m_netTexture;

  void drawPath(sf::RenderTexture &w, const Ball &ball) const;

public:
  WorldRenderer();
  void draw(sf::RenderTexture &w, const Net &net) const;
  void draw(sf::RenderTexture &w, const Ball &ball) const;
};
