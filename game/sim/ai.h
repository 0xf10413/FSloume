#pragma once

#include "sim/ball.h"
#include "sim/shockwave.h"
#include "sim/slime.h"

/* An AI to attach to a slime */
class AI {
public:
  enum Difficulty {
    DISABLED, // does nothing
    EASY,     // moves and jumps, to reach the ball or to dodge a shockwave
    NORMAL,   // can double jump, dash and land fast
    HARD,     // attacks with ground pounds
  };

private:
  Difficulty m_difficulty;

public:
  AI(Difficulty d);
  /// hitsNext tells whether the slime makes the first hit of the predicted path
  /// if it stays where it is.
  void interact(Slime &s, const Ball &b, const sf::Vector2f &dangerPt,
                bool hitsNext, const Shockwave &sw);
};
