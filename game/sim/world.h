#pragma once

#include "entities/ball.h"
#include "entities/command.h"
#include "entities/net.h"
#include "entities/shockwave.h"
#include "entities/slime.h"
#include "tools/ia.h"
#include <vector>

/// The rules of the game: plays one point, without drawing anything.
class World {
public:
  /// Which slime serves
  enum class Serve { LEFT, RIGHT };

  /// Whether the point is still being played, or which side lost it
  enum class State { PLAYING, LEFT_LOST, RIGHT_LOST };

  /// Who plays the point, and whether it can end
  struct Settings {
    // DISABLED leaves the slime to a human
    IA::Difficulty leftAI = IA::DISABLED, rightAI = IA::DISABLED;
    // The ball may touch the ground, nobody ever loses
    bool endless = false;
  };

  /// The ball bouncing on a slime
  struct Hit {
    sf::Vector2f position; // of the ball
    sf::Vector2f offset;   // from the slime's centre to the ball's
    float speed;           // of the ball, before the bounce
  };

private:
  Settings m_settings;
  Slime m_leftSlime, m_rightSlime;
  Ball m_ball;
  Net m_net;

  // Named after the slime that sends them: the left one hits the right slime
  ShockWave m_leftShockwave, m_rightShockwave;

  // Where the ball is about to land, off-screen if it is not
  sf::Vector2f m_dangerPt;

  std::vector<Hit> m_hits;

  /// Predicts the path of the ball if the slimes keep their current speed.
  void predict(float dt);

  /**
   * @brief Computes collisions for a time interval dt.
   * The speeds are assumed already computed.
   *
   * @param dt Time interval to consider.
   * @param fake True if this only predicts the future
   */
  void collide(float dt, bool fake);
  void collideWithSlime(const Slime &slime, float dt, bool fake);
  void collideWithShockwaves();

public:
  World(const Settings &settings, Serve serve = Serve::LEFT);

  /// Advances the game by dt seconds. An AI only overrides the horizontal
  /// moves of its command: leave the command empty to let it play alone.
  State update(const Command &left, const Command &right, float dt);

  const Slime &getLeftSlime() const;
  const Slime &getRightSlime() const;
  const Ball &getBall() const;
  const Net &getNet() const;
  const ShockWave &getLeftShockwave() const;
  const ShockWave &getRightShockwave() const;
  sf::Vector2f getDangerPoint() const;

  /// What the ball bounced on during the last update.
  const std::vector<Hit> &getHits() const;
};
