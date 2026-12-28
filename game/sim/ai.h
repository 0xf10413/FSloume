#pragma once

#include "sim/ball.h"
#include "sim/shockwave.h"
#include "sim/slime.h"

/* An AI to attach to a slime */
class AI {
public:
  enum Difficulty {
    DISABLED, // does nothing
    TOO_EASY, // only moves left and right
    EASY,     // can jump, to reach the ball or to dodge a shockwave
    NORMAL,   // can double jump, dash and land fast
    HARD,     // attacks with ground pounds
  };

private:
  Difficulty m_difficulty;

public:
  AI(Difficulty d);
  void interact(Slime &s, const Ball &b, const sf::Vector2f &dangerPt,
                const Shockwave &sw);
};
