#pragma once

#include "sim/ai.h"
#include "sim/ball.h"
#include "sim/command.h"
#include "sim/net.h"
#include "sim/shockwave.h"
#include "sim/slime.h"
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
    // DISABLED leaves the slime to a player
    AI::Difficulty leftAI = AI::DISABLED, rightAI = AI::DISABLED;
    // The ball may touch the ground, nobody ever loses
    bool endless = false;
  };

  /// The ball bouncing on a slime
  struct Hit {
    sf::Vector2f position; // of the ball
    sf::Vector2f normal;   // to the slime, unit vector towards the ball
    float speed;           // of the ball, before the bounce
  };

  /// A slime landing from a ground pound
  struct GroundPoundLanding {
    sf::Vector2f position; // of the slime
    bool isLeft;           // Is it the left slime?
  };

private:
  Settings m_settings;
  Slime m_leftSlime, m_rightSlime;
  Ball m_ball;
  Net m_net;

  // Named after the slime that sends them: the left one threatens the right
  // slime
  Shockwave m_leftShockwave, m_rightShockwave;

  // Where the ball is about to land, off-screen if it is not
  sf::Vector2f m_dangerPt;

  // Which slime makes the first hit of the predicted path
  enum class NextHit { NONE, LEFT, RIGHT };
  NextHit m_nextHit;

  std::vector<Hit> m_hits;
  std::vector<GroundPoundLanding> m_groundPoundLandings;

  /// Predicts the path of the ball if the slimes keep their current
  /// horizontal speed.
  void predict(float dt);

  /**
   * @brief Computes collisions for a time interval dt.
   * The speeds are assumed already computed.
   *
   * @param dt Time interval to consider.
   * @param predicted True for a predicted step
   */
  void collide(float dt, bool predicted);
  void collideWithSlime(const Slime &slime, float dt, bool predicted);
  void collideWithShockwaves();

  /// Starts the shockwave of a slime that just landed from a ground pound.
  void sendShockwave(Slime &slime, Shockwave &shockwave);

public:
  World(const Settings &settings, Serve serve = Serve::LEFT);

  /// Advances the world by one step of dt seconds. The command of an AI slime
  /// is ignored.
  State update(const Command &left, const Command &right, float dt);

  const Slime &getLeftSlime() const;
  const Slime &getRightSlime() const;
  const Ball &getBall() const;
  const Net &getNet() const;
  const Shockwave &getLeftShockwave() const;
  const Shockwave &getRightShockwave() const;
  sf::Vector2f getDangerPoint() const;

  /// The hits of the last step.
  const std::vector<Hit> &getHits() const;

  /// The landings from a ground pound of the last step.
  const std::vector<GroundPoundLanding> &getGroundPoundLandings() const;
};
