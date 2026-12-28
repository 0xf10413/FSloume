#pragma once

#include "sim/ball.h"
#include "sim/net.h"
#include "sim/shockwave.h"
#include "sim/slime.h"
#include <SFML/Graphics.hpp>
#include <memory>

/// Draws the world. It only reads it: the world knows nothing about graphics.
class WorldRenderer {
private:
  std::shared_ptr<sf::Texture> m_ballTexture, m_netTexture,
      m_dangerPointTexture, m_leftShockwaveTexture, m_rightShockwaveTexture,
      m_leftSlimeTexture, m_rightSlimeTexture, m_leftPupilTexture,
      m_rightPupilTexture;

  void drawPupil(sf::RenderTexture &w, const Slime &slime,
                 sf::Vector2f lookAt) const;
  void drawPath(sf::RenderTexture &w, const Ball &ball) const;

public:
  WorldRenderer();
  void draw(sf::RenderTexture &w, const Slime &slime,
            sf::Vector2f lookAt) const;
  void draw(sf::RenderTexture &w, const Net &net) const;
  void draw(sf::RenderTexture &w, const Ball &ball) const;
  void draw(sf::RenderTexture &w, const Shockwave &shockwave) const;
  void drawDangerPoint(sf::RenderTexture &w, sf::Vector2f position) const;
};
