#include "render/world_renderer.h"
#include "config.h"
#include "rc_manager.h"

WorldRenderer::WorldRenderer()
    : m_ballTexture(ResourceManager::getTexture("ball")),
      m_netTexture(ResourceManager::getTexture("net")),
      m_dangerPointTexture(ResourceManager::getTexture("danger_pt")),
      m_leftShockwaveTexture(ResourceManager::getTexture("rShockwave")),
      m_rightShockwaveTexture(ResourceManager::getTexture("bShockwave")) {}

void WorldRenderer::draw(sf::RenderTexture &w, const Net &net) const {
  sf::Sprite sprite(*m_netTexture);
  sprite.setPosition(net.getBox().position);
  w.draw(sprite);
}

void WorldRenderer::draw(sf::RenderTexture &w, const Ball &ball) const {
  drawPath(w, ball);

  const float radius = CG::BALL_RADIUS;
  sf::Sprite sprite(*m_ballTexture);
  sprite.setPosition(ball.getPosition() - sf::Vector2f(radius, radius));
  w.draw(sprite);
}

void WorldRenderer::draw(sf::RenderTexture &w,
                         const ShockWave &shockwave) const {
  sf::Sprite sprite(shockwave.isGoingRight() ? *m_rightShockwaveTexture
                                             : *m_leftShockwaveTexture);
  sprite.setPosition(
      shockwave.getPosition() -
      sf::Vector2f(CG::SHOCKWAVE_WIDTH / 2, CG::SHOCKWAVE_HEIGHT));
  w.draw(sprite);
}

void WorldRenderer::drawDangerPoint(sf::RenderTexture &w,
                                    sf::Vector2f position) const {
  sf::Sprite sprite(*m_dangerPointTexture);
  sprite.setPosition(position - sf::Vector2f(CG::BALL_RADIUS, CG::BALL_RADIUS));
  w.draw(sprite);
}

void WorldRenderer::drawPath(sf::RenderTexture &w, const Ball &ball) const {
  const std::vector<sf::Vector2f> &path = ball.getPath();
  sf::VertexArray line(sf::PrimitiveType::LineStrip, path.size());
  for (size_t i = 0; i < path.size(); ++i) {
    // La couleur indique le côté du terrain, et s'estompe avec le temps
    const float x = path[i].x;
    line[i].position = path[i];
    line[i].color =
        sf::Color(x > CG::WIDTH / 2 ? 255 : 0, x < CG::WIDTH / 2 ? 255 : 0, 255,
                  255 - 255 * i / CG::BALL_ANTICIPATION);
  }
  w.draw(line);
}
