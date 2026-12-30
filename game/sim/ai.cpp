#include "sim/ai.h"
#include "config.h"
#include <cmath>

AI::AI(Difficulty d) : m_difficulty(d) {}

void AI::interact(Slime &s, const Ball &b, const sf::Vector2f &dangerPt,
                  bool hitsNext, const Shockwave &sw) {
  if (m_difficulty == DISABLED)
    return;

  // Jump to send back the ball
  if (std::abs(b.getPosition().x - s.m_x) < CG::SLIME_HEIGHT &&
      std::abs(b.getPosition().y - s.m_y) <
          CG::JUMP_MAX_HEIGHT + CG::SLIME_HEIGHT)
    if (!s.jump() && m_difficulty >= NORMAL)
      s.doubleJump();

  bool dodge_shockwave =
      std::abs(sw.getPosition().x - s.m_x) < 2 * CG::SLIME_WIDTH &&
      (s.m_isLeft ? sw.getPosition().x > s.m_x : sw.getPosition().x < s.m_x) &&
      s.m_vy >= 0;
  if (dodge_shockwave)
    if (!s.jump() && m_difficulty >= NORMAL)
      s.doubleJump();

  if (s.isPushedBack())
    return;

  s.m_vx = 0;

  if (dangerPt.x >= 0 /*&& (std::abs(dangerPt.x - s.m_x) > 4)*/
      && ((s.m_isLeft && dangerPt.x <= CG::WIDTH / 2) ||
          (!s.m_isLeft && dangerPt.x >= CG::WIDTH / 2))) {
    if (s.m_x < dangerPt.x)
      s.m_vx = CG::SLIME_HORIZONTAL_SPEED;
    else
      s.m_vx = -CG::SLIME_HORIZONTAL_SPEED;
    // If the slime hits the ball first, the danger point changes as soon as the
    // slime moves: do not rush toward it
    if (!hitsNext && std::abs(s.m_x - dangerPt.x) > CG::SLIME_WIDTH) {
      if (s.m_onGround && m_difficulty >= NORMAL)
        s.m_vx *= 2;
      else if (!dodge_shockwave && m_difficulty >= NORMAL)
        s.fastLanding();
    }
  } else if (!hitsNext) /* no danger right now */
  {
    // If the slime hits the ball next, it is already well placed: moving away
    // would bring the danger point back
    if (std::abs(s.m_x - b.getPosition().x) < CG::SLIME_WIDTH / 5)
      s.m_vx = (s.m_isLeft ? -1 : 1) * CG::SLIME_HORIZONTAL_SPEED;
    if (!s.m_isLeft &&
        b.getPosition().x < CG::WIDTH / 2) // Move back to the center
    {
      if (s.m_x < 3 * CG::WIDTH / 4)
        s.m_vx = CG::SLIME_HORIZONTAL_SPEED;
      else if (s.m_x - 3 * CG::WIDTH / 4 > 4) // Avoid jitter
        s.m_vx = -CG::SLIME_HORIZONTAL_SPEED;
    } else if (s.m_isLeft && (b.getPosition().x > CG::WIDTH / 2)) {
      if (s.m_x < CG::WIDTH / 4)
        s.m_vx = CG::SLIME_HORIZONTAL_SPEED;
      else if (s.m_x - CG::WIDTH / 4 > 4) // Avoid jitter
        s.m_vx = -CG::SLIME_HORIZONTAL_SPEED;
    }

    /* begin a ground pound */
    if (m_difficulty >= HARD && !b.changesSide() &&
        (s.m_isLeft ? b.getPosition().x > CG::WIDTH / 2
                    : b.getPosition().x < CG::WIDTH / 2)) {
      switch (s.m_movingv_status) {
      case Slime::MovingVStatus::STOPPED:
        s.jump();
        break;
      case Slime::MovingVStatus::JUMPING:
        s.doubleJump();
        break;
      case Slime::MovingVStatus::DOUBLE_JUMPING:
        s.m_groundPoundY = s.m_y;
        if (s.canGroundPound(true))
          s.fastLanding();
        break;
      case Slime::MovingVStatus::FAST_LANDING:
        s.m_groundPoundY = s.m_y;
        s.groundPound();
        break;
      case Slime::MovingVStatus::GROUND_POUND:
        break;
      case Slime::MovingVStatus::PUSHED_BACK:
        break;
      }
    }
  }

  if (s.updateGroundPound())
    s.m_vx = 0;
}
