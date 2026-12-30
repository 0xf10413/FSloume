#pragma once

#include "sim/body.h"
#include "sim/command.h"
#include <SFML/Graphics/Rect.hpp>

class Slime : public Body {
private:
  friend class AI;
  enum class MovingHStatus {
    STOPPED,
    MOVING,
    MOVING_WAIT,
    DASHING,
    PUSHED_BACK
  };
  enum class MovingVStatus {
    STOPPED,
    JUMPING,
    DOUBLE_JUMPING,
    PUSHED_BACK,
    FAST_LANDING,
    GROUND_POUND
  };
  enum Direction { LEFT, RIGHT, UP, DOWN, NONE };

  bool m_isLeft;
  MovingHStatus m_movingh_status[2]; // Left and right movement status
  MovingVStatus m_movingv_status,
      m_prev_movingv_status; // Vertical movement status
  // Value of m_y (smaller is higher) recorded to decide whether a ground pound
  // is allowed, and to animate it
  float m_groundPoundY;
  // Simulated seconds since each timer was last reset: left released,
  // right released, last jump. Advanced by move(), never by predicted steps.
  float m_moving_timer[3];
  bool m_shockwave_ready; // A pending shockwave
  sf::FloatRect m_clamp;

  bool jump();
  bool doubleJump();
  bool fastLanding();
  bool groundPound();
  bool canGroundPound(bool tolerant);
  // Goes on with the ground pound, if there is one: the slime hops, spins, then
  // dives. Returns true if this prevents it from moving left or right.
  bool updateGroundPound();

public:
  /**
   * \param isLeft Is the slime on the left side (looking toward the right side)
   * ?
   */
  Slime(bool isLeft);

  void pushBack();
  void prepareMove(const Command &command); // Store the requested speeds
  void move(float dt, bool predicted = false);

  bool fetchShockwave(); // Fetch the shockwave if it is ready
  bool isPushedBack();   // Are we being pushed back by a shockwave?
  bool isDoubleJumping() const;

  /* Position of the middle of the flat side */
  void setX(float nx);
  void setY(float ny);
  sf::Vector2f getPosition() const;
  sf::Vector2f getSpeed() const;
  sf::Angle getTheta() const;
  bool isLeft() const;

  /* Constraints */
  void clampTo(const sf::FloatRect &rect);
  void stopX();

  virtual void pushState() override;
  virtual void popState() override;
};
