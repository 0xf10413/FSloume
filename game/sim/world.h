#pragma once

#include "entities/ball.h"
#include "entities/command.h"
#include "entities/net.h"
#include "entities/shockwave.h"
#include "entities/slime.h"

/// The rules of the game: moves the entities, without drawing anything.
class World {
public:
  enum class State { PLAYING, LEFT_LOST, RIGHT_LOST };

private:
  Slime m_leftSlime, m_rightSlime;
  Ball m_ball;
  Net m_net;

  // Where the ball is about to land, off-screen if it is not
  sf::Vector2f m_dangerPt;

  // A shockwave. Currently mostly unused.
  ShockWave m_shockwave;

  /**
   * @brief Performs an update of all the states after a collision.
   *
   * @param dt Duration to consider
   * @param fakeUpdate True if this only predicts the future
   */
  void internalUpdate(float dt, bool fakeUpdate);

  /**
   * @brief Computes collisions for an time interval dt.
   * The speeds are assumed already computed.
   *
   * @param dt Time interval to consider.
   */
  void collide(float dt);

public:
  World();

  /// Advances the game by dt seconds. The AI plays the right slime.
  State update(const Command &left, float dt);

  const Ball &getBall() const;
};
