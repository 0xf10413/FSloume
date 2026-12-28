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
    MOVING_FAST,
    FORCE_RETREAT
  };
  enum class MovingVStatus {
    STOPPED,
    JUMPING,
    JUMPING_WAIT,
    DOUBLE_JUMPING,
    FORCE_JUMPING,
    FAST_LAND,
    GROUND_POUND
  };
  enum Direction { LEFT, RIGHT, UP, DOWN, NONE };

  bool m_alignLeft;
  MovingHStatus m_movingh_status[2]; // Left and right movement status
  MovingVStatus m_movingv_status,
      m_prev_movingv_status; // Vertical movement status
  // Value of m_y (smaller is higher) recorded to decide whether a ground pound
  // is allowed, and to animate it
  float m_groundPoundY;
  // Simulated seconds since each timer was last reset: left key released, right
  // key released, last jump. Advanced by move(), never by predicted steps.
  float m_moving_timer[3];
  bool m_shockwave_ready; // A pending shockwave
  sf::FloatRect m_clamp;

  bool jump();
  bool doubleJump();
  bool antijump();
  bool groundPound();
  bool canGroundPound(bool tolerant);

public:
  /**
   * \param isLeft Is the slime on the left side (looking toward the right side)
   * ?
   */
  Slime(bool isLeft);

  void forceShock();
  void prepareMove(const Command &command); // Store the requested speeds
  void move(float dt, bool fake = false);

  bool fetchShockwave(); // Fetch the shockwave if it is ready
  bool lockedRetreat();  // Are we being pushed back by a shockwave?

  /* Position of the center of mass */
  void setX(float nx);
  void setY(float ny);
  void setTheta(sf::Angle theta);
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
