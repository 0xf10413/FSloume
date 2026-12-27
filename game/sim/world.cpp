#include "sim/world.h"
#include "config.h"
#include "tools/ia.h"
#include "tools/utils.h"

World::World() : m_leftSlime(true), m_rightSlime(false), m_shockwave(true) {
  m_leftSlime.reinit();
  m_leftSlime.setX(CG::WIDTH / 4);
  m_leftSlime.setY(CG::HEIGHT);
  m_leftSlime.clampTo(sf::FloatRect(
      sf::Vector2f(0, 0),
      sf::Vector2f(CG::WIDTH / 2 - CG::NET_WIDTH / 2, CG::HEIGHT)));

  m_rightSlime.reinit();
  m_rightSlime.setX(3 * CG::WIDTH / 4);
  m_rightSlime.setY(CG::HEIGHT);
  m_rightSlime.clampTo(sf::FloatRect(
      sf::Vector2f(CG::WIDTH / 2 + CG::NET_WIDTH / 2, 0),
      sf::Vector2f(CG::WIDTH / 2 - CG::NET_WIDTH / 2, CG::HEIGHT)));

  m_ball.reinit();
  m_ball.setX(CG::WIDTH / 4);
  m_ball.setY(CG::HEIGHT / 2);
  m_ball.clampTo(
      sf::FloatRect(sf::Vector2f(0, 0), sf::Vector2f(CG::WIDTH, CG::HEIGHT)));

  m_net.setPosition(CG::WIDTH / 2, CG::HEIGHT - CG::NET_HEIGHT / 2);
}

World::State World::update(const Command &left, float dt) {
  m_leftSlime.prepareMove(left);
  IA(IA::Difficulty::NORMAL)
      .interact(m_rightSlime, m_ball, m_dangerPt, m_shockwave);

  m_leftSlime.pushState();
  m_rightSlime.pushState();
  m_ball.pushState();

  // Run the simulation and update the dangerpoint
  m_dangerPt = {-100, -100};
  m_ball.clearPath();
  for (int i = 0; i < CG::BALL_ANTICIPATION; ++i) {
    internalUpdate(dt, true);
    m_ball.extendPath();
    if (m_ball.getOnGround()) {
      m_dangerPt = m_ball.getPosition();
      break;
    }
  }

  m_leftSlime.popState();
  m_rightSlime.popState();
  m_ball.popState();

  internalUpdate(dt, false);

  if (!m_ball.getOnGround())
    return State::PLAYING;
  return m_ball.getPosition().x <= CG::WIDTH / 2 ? State::LEFT_LOST
                                                 : State::RIGHT_LOST;
}

const Ball &World::getBall() const { return m_ball; }

void World::internalUpdate(float dt, bool fakeUpdate) {
  collide(dt);
  m_leftSlime.move(dt, fakeUpdate);
  m_rightSlime.move(dt, fakeUpdate);
  m_ball.move(dt);
}

void World::collide(float dt) {
  /* Left slime and ball */
  float t = collideTwoCircles(m_leftSlime.getPosition(), CG::SLIME_HEIGHT,
                              m_leftSlime.getSpeed(), m_ball.getPosition(),
                              CG::BALL_RADIUS, m_ball.getSpeed(), dt);

  if (t >= 0.) {
    sf::Vector2f v1 = m_leftSlime.getSpeed();
    sf::Vector2f x1 = m_leftSlime.getPosition() + t * v1;
    sf::Vector2f v2 = m_ball.getSpeed();
    sf::Vector2f x2 = m_ball.getPosition() + t * v2;

    sf::Vector2f deltaX = x2 - x1;
    sf::Vector2f v2p =
        v2 - 2 * (v2 - v1).dot(deltaX) * deltaX / deltaX.lengthSquared();
    v2p *= CG::BALL_ELASTICITY * CG::SLIME_ELASTICITY;
    m_ball.setSpeed(v2p);
  }

  /* Right slime and ball */
  t = collideTwoCircles(m_rightSlime.getPosition(), CG::SLIME_HEIGHT,
                        m_rightSlime.getSpeed(), m_ball.getPosition(),
                        CG::BALL_RADIUS, m_ball.getSpeed(), dt);
  if (t >= 0.) // Intersection !
  {
    sf::Vector2f v1 = m_rightSlime.getSpeed();
    sf::Vector2f x1 = m_rightSlime.getPosition() + t * v1;
    sf::Vector2f v2 = m_ball.getSpeed();
    sf::Vector2f x2 = m_ball.getPosition() + t * v2;

    sf::Vector2f deltaX = x2 - x1;
    sf::Vector2f v2p =
        v2 - 2 * (v2 - v1).dot(deltaX) * deltaX / deltaX.lengthSquared();
    v2p *= CG::BALL_ELASTICITY * CG::SLIME_ELASTICITY;
    m_ball.setSpeed(v2p);
  }

  /* Crush shielding */
  m_ball.setSpeed(uncrushCircleFromRecAndCircle(
      m_ball.getPosition(), CG::BALL_RADIUS, m_ball.getSpeed(),
      m_leftSlime.getPosition(), CG::SLIME_WIDTH / 2));
  m_ball.setSpeed(uncrushCircleFromRecAndCircle(
      m_ball.getPosition(), CG::BALL_RADIUS, m_ball.getSpeed(),
      m_rightSlime.getPosition(), CG::SLIME_WIDTH / 2));

  /* Net and ball */
  sf::Vector2f bounce =
      collideWithFixRectangle(m_net.getBox(), m_ball.getPosition(),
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
