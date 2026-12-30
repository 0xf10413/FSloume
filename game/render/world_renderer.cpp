#include "render/world_renderer.h"
#include "config.h"
#include "rc_manager.h"

WorldRenderer::WorldRenderer()
    : m_ballTexture(ResourceManager::getTexture("ball")),
      m_netTexture(ResourceManager::getTexture("net")),
      m_dangerPointTexture(ResourceManager::getTexture("danger_pt")),
      m_leftShockwaveTexture(ResourceManager::getTexture("bShockwave")),
      m_rightShockwaveTexture(ResourceManager::getTexture("rShockwave")),
      m_leftSlimeTexture(ResourceManager::getTexture("bSlime")),
      m_rightSlimeTexture(ResourceManager::getTexture("rSlime")),
      m_leftPupilTexture(ResourceManager::getTexture("bEye")),
      m_rightPupilTexture(ResourceManager::getTexture("rEye")) {}

void WorldRenderer::resetEffects() {
  m_leftSlimeEffect = SlimeEffect();
  m_rightSlimeEffect = SlimeEffect();
  m_ballEffect = BallEffect();
}

void WorldRenderer::animate(const World &world, float dt) {
  m_leftSlimeEffect.animate(world.getLeftSlime(), dt);
  m_rightSlimeEffect.animate(world.getRightSlime(), dt);
  m_ballEffect.animate(world.getBall(), dt);
}

void WorldRenderer::draw(sf::RenderTexture &w, const Slime &slime,
                         sf::Vector2f lookAt) const {
  sf::Sprite sprite(slime.isLeft() ? m_leftSlimeTexture : m_rightSlimeTexture);
  sprite.setOrigin(sf::Vector2f(CG::SLIME_WIDTH / 2, CG::SLIME_HEIGHT / 2));
  sprite.setPosition(slime.getPosition() -
                     sf::Vector2f(0, CG::SLIME_HEIGHT / 2));
  sprite.setRotation(slime.getTheta());

  const SlimeEffect &effect =
      slime.isLeft() ? m_leftSlimeEffect : m_rightSlimeEffect;
  const sf::Transform transform = effect.getTransform();
  w.draw(effect);
  w.draw(sprite, transform);
  drawPupil(w, slime, lookAt, transform);
}

void WorldRenderer::drawPupil(sf::RenderTexture &w, const Slime &slime,
                              sf::Vector2f lookAt,
                              const sf::Transform &transform) const {
  // The eye is shifted toward the net, and rotates with the slime
  const float offset =
      slime.isLeft() ? CG::SLIME_WIDTH / 4 : -CG::SLIME_WIDTH / 4;
  const sf::Vector2f eye = slime.getPosition() -
                           sf::Vector2f(0, CG::SLIME_HEIGHT / 2) +
                           sf::Vector2f(offset, 0).rotatedBy(slime.getTheta());

  // The pupil touches the edge of the eye, toward the point being looked at
  const float radius = CG::PUPIL_RADIUS;
  const sf::Vector2f direction = lookAt - eye;
  const sf::Vector2f pupil =
      eye + direction * ((CG::EYE_RADIUS - radius) / direction.length());

  sf::Sprite sprite(slime.isLeft() ? m_leftPupilTexture : m_rightPupilTexture);
  sprite.setPosition(pupil - sf::Vector2f(radius, radius));
  w.draw(sprite, transform);
}

void WorldRenderer::draw(sf::RenderTexture &w, const Net &net) const {
  sf::Sprite sprite(m_netTexture);
  sprite.setPosition(net.getBox().position);
  w.draw(sprite);
}

void WorldRenderer::draw(sf::RenderTexture &w, const Ball &ball) const {
  drawPath(w, ball);

  const float radius = CG::BALL_RADIUS;
  sf::Sprite sprite(m_ballTexture);
  sprite.setPosition(ball.getPosition() - sf::Vector2f(radius, radius));
  w.draw(sprite, m_ballEffect.getTransform(ball));
}

void WorldRenderer::draw(sf::RenderTexture &w,
                         const Shockwave &shockwave) const {
  sf::Sprite sprite(shockwave.isLeft() ? m_leftShockwaveTexture
                                       : m_rightShockwaveTexture);
  sprite.setPosition(
      shockwave.getPosition() -
      sf::Vector2f(CG::SHOCKWAVE_WIDTH / 2, CG::SHOCKWAVE_HEIGHT));
  w.draw(sprite);
}

void WorldRenderer::drawDangerPoint(sf::RenderTexture &w,
                                    sf::Vector2f position) const {
  sf::Sprite sprite(m_dangerPointTexture);
  sprite.setPosition(position - sf::Vector2f(CG::BALL_RADIUS, CG::BALL_RADIUS));
  w.draw(sprite);
}

void WorldRenderer::drawPath(sf::RenderTexture &w, const Ball &ball) const {
  const std::vector<sf::Vector2f> &path = ball.getPath();
  sf::VertexArray line(sf::PrimitiveType::LineStrip, path.size());
  for (size_t i = 0; i < path.size(); ++i) {
    // The color tells the side of the court, and fades over time
    const float x = path[i].x;
    // The path was predicted before the ball moved
    line[i].position = i == 0 ? ball.getPosition() : path[i];
    line[i].color =
        sf::Color(x > CG::WIDTH / 2 ? 255 : 0, x < CG::WIDTH / 2 ? 255 : 0, 255,
                  255 - 255 * i / CG::BALL_PREDICTED_STEPS);
  }
  w.draw(line);
}
