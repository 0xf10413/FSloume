#pragma once

#include "render/ball_effect.h"
#include "render/slime_effect.h"
#include "sim/world.h"
#include <SFML/Graphics.hpp>

/// Draws the world. It only reads it: the world knows nothing about graphics.
class WorldRenderer {
private:
  const sf::Texture &m_ballTexture, &m_netTexture, &m_dangerPointTexture,
      &m_leftShockwaveTexture, &m_rightShockwaveTexture, &m_leftSlimeTexture,
      &m_rightSlimeTexture, &m_leftPupilTexture, &m_rightPupilTexture;
  SlimeEffect m_leftSlimeEffect, m_rightSlimeEffect;
  BallEffect m_ballEffect;

  void drawPupil(sf::RenderTexture &w, const Slime &slime, sf::Vector2f lookAt,
                 const sf::Transform &transform) const;
  void drawPath(sf::RenderTexture &w, const Ball &ball) const;

public:
  WorldRenderer();
  void resetEffects();
  void animate(const World &world, float dt);
  void draw(sf::RenderTexture &w, const Slime &slime,
            sf::Vector2f lookAt) const;
  void draw(sf::RenderTexture &w, const Net &net) const;
  void draw(sf::RenderTexture &w, const Ball &ball) const;
  void draw(sf::RenderTexture &w, const Shockwave &shockwave) const;
  void drawDangerPoint(sf::RenderTexture &w, sf::Vector2f position) const;
};
