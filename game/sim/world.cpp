#include "sim/world.h"
#include "config.h"
#include "sim/geometry.h"
#include <cmath>

World::World(const Settings &settings, Serve serve)
    : m_settings(settings), m_leftSlime(true), m_rightSlime(false),
      m_leftShockwave(true), m_rightShockwave(false), m_dangerPt(-100, -100),
      m_nextHit(NextHit::NONE) {
  const sf::Vector2f half(CG::WIDTH / 2 - CG::NET_WIDTH / 2, CG::HEIGHT);

  m_leftSlime.setX(CG::WIDTH / 4);
  m_leftSlime.setY(CG::HEIGHT);
  m_leftSlime.clampTo(sf::FloatRect(sf::Vector2f(0, 0), half));
  m_leftShockwave.setPosition(CG::WIDTH, CG::HEIGHT);

  m_rightSlime.setX(3 * CG::WIDTH / 4);
  m_rightSlime.setY(CG::HEIGHT);
  m_rightSlime.clampTo(
      sf::FloatRect(sf::Vector2f(CG::WIDTH / 2 + CG::NET_WIDTH / 2, 0), half));
  m_rightShockwave.setPosition(0, CG::HEIGHT);

  m_ball.setX(serve == Serve::LEFT ? CG::WIDTH / 4 : 3 * CG::WIDTH / 4);
  m_ball.setY(2 * CG::HEIGHT / 3);
  m_ball.clampTo(
      sf::FloatRect(sf::Vector2f(0, 0), sf::Vector2f(CG::WIDTH, CG::HEIGHT)));

  m_net.setPosition(CG::WIDTH / 2, CG::HEIGHT - CG::NET_HEIGHT / 2);
}

World::State World::update(const Command &left, const Command &right,
                           float dt) {
  m_hits.clear();
  m_groundPoundLandings.clear();

  m_leftSlime.prepareMove(m_settings.leftAI == AI::DISABLED ? left : Command{});
  m_rightSlime.prepareMove(m_settings.rightAI == AI::DISABLED ? right
                                                              : Command{});

  predict(dt);

  AI(m_settings.leftAI)
      .interact(m_leftSlime, m_ball, m_dangerPt, m_nextHit == NextHit::LEFT,
                m_rightShockwave);
  AI(m_settings.rightAI)
      .interact(m_rightSlime, m_ball, m_dangerPt, m_nextHit == NextHit::RIGHT,
                m_leftShockwave);

  collide(dt, false);
  m_ball.move(dt);
  m_leftSlime.move(dt);
  m_rightSlime.move(dt);

  sendShockwave(m_leftSlime, m_leftShockwave);
  m_leftShockwave.move(dt);
  sendShockwave(m_rightSlime, m_rightShockwave);
  m_rightShockwave.move(dt);

  if (!m_ball.getOnGround() || m_settings.endless)
    return State::PLAYING;
  return m_ball.getPosition().x > CG::WIDTH / 2 ? State::RIGHT_LOST
                                                : State::LEFT_LOST;
}

const Slime &World::getLeftSlime() const { return m_leftSlime; }
const Slime &World::getRightSlime() const { return m_rightSlime; }
const Ball &World::getBall() const { return m_ball; }
const Net &World::getNet() const { return m_net; }
const Shockwave &World::getLeftShockwave() const { return m_leftShockwave; }
const Shockwave &World::getRightShockwave() const { return m_rightShockwave; }
sf::Vector2f World::getDangerPoint() const { return m_dangerPt; }
const std::vector<World::Hit> &World::getHits() const { return m_hits; }
const std::vector<World::GroundPoundLanding> &
World::getGroundPoundLandings() const {
  return m_groundPoundLandings;
}

void World::predict(float dt) {
  m_leftSlime.pushState();
  m_rightSlime.pushState();
  m_ball.pushState();

  // Between two AIs, predict as if the slimes stood still
  if (m_settings.leftAI != AI::DISABLED && m_settings.rightAI != AI::DISABLED) {
    m_leftSlime.stopX();
    m_rightSlime.stopX();
  }

  m_dangerPt = {-100, -100};
  m_nextHit = NextHit::NONE;
  m_ball.clearPath();
  for (int i = 0; i < CG::BALL_PREDICTED_STEPS; ++i) {
    m_ball.extendPath();
    if (m_ball.getOnGround() && !m_settings.endless) {
      m_dangerPt = m_ball.getPosition();
      break;
    }
    collide(dt, true);
    m_ball.move(dt);
    m_leftSlime.move(dt, true);
    m_rightSlime.move(dt, true);
  }

  m_leftSlime.popState();
  m_rightSlime.popState();
  m_ball.popState();
}

void World::collide(float dt, bool predicted) {
  if (!predicted)
    collideWithShockwaves();

  collideWithSlime(m_leftSlime, dt, predicted);
  collideWithSlime(m_rightSlime, dt, predicted);

  /* Crush shielding */
  m_ball.setSpeed(uncrushCircleFromRecAndCircle(
      m_ball.getPosition(), CG::BALL_RADIUS, m_ball.getSpeed(),
      m_leftSlime.getPosition(), CG::SLIME_WIDTH / 2));
  m_ball.setSpeed(uncrushCircleFromRecAndCircle(
      m_ball.getPosition(), CG::BALL_RADIUS, m_ball.getSpeed(),
      m_rightSlime.getPosition(), CG::SLIME_WIDTH / 2));

  /* Net and ball */
  sf::Vector2f bounce =
      collideWithFixedRectangle(m_net.getBox(), m_ball.getPosition(),
                                CG::BALL_RADIUS, m_ball.getSpeed(), dt);

  if (bounce.lengthSquared() != 0.) {
    auto speed = m_ball.getSpeed();
    if (bounce.x != 0.)
      speed.x = copysignf(speed.x, bounce.x);
    if (bounce.y != 0.)
      speed.y = copysignf(speed.y, bounce.y);
    m_ball.setSpeed(speed);
  }
}

void World::collideWithSlime(const Slime &slime, float dt, bool predicted) {
  const float t = collideTwoCircles(slime.getPosition(), CG::SLIME_HEIGHT,
                                    slime.getSpeed(), m_ball.getPosition(),
                                    CG::BALL_RADIUS, m_ball.getSpeed(), dt);
  if (t < 0.)
    return;

  /* cf. https://en.wikipedia.org/wiki/Elastic_collision
   * The slime is considered much heavier than the ball */
  sf::Vector2f v1 = slime.getSpeed();
  sf::Vector2f x1 = slime.getPosition() + t * v1;
  sf::Vector2f v2 = m_ball.getSpeed();
  sf::Vector2f x2 = m_ball.getPosition() + t * v2;

  sf::Vector2f deltaX = x2 - x1;
  sf::Vector2f v2p =
      v2 - 2 * (v2 - v1).dot(deltaX) * deltaX / deltaX.lengthSquared();
  v2p *= CG::BALL_ELASTICITY * CG::SLIME_ELASTICITY;
  m_ball.setSpeed(v2p);

  if (!predicted)
    m_hits.push_back({x2, deltaX, v2.length()});
  else if (m_nextHit == NextHit::NONE)
    m_nextHit = slime.isLeft() ? NextHit::LEFT : NextHit::RIGHT;
}

void World::sendShockwave(Slime &slime, Shockwave &shockwave) {
  if (!slime.fetchShockwave())
    return;
  const sf::Vector2f position = slime.getPosition();
  shockwave.setPosition(position.x, position.y);
  m_groundPoundLandings.push_back({position, slime.isLeft()});
}

void World::collideWithShockwaves() {
  if (m_leftShockwave.touchesFlatSide(m_rightSlime.getPosition(),
                                      CG::SLIME_WIDTH))
    m_rightSlime.pushBack();
  if (m_rightShockwave.touchesFlatSide(m_leftSlime.getPosition(),
                                       CG::SLIME_WIDTH))
    m_leftSlime.pushBack();
  if (m_leftShockwave.touchesDisc(m_ball.getPosition(), CG::BALL_RADIUS) ||
      m_rightShockwave.touchesDisc(m_ball.getPosition(), CG::BALL_RADIUS))
    m_ball.forceBounce();
}
