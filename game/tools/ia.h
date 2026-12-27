#pragma once

#include "entities/ball.h"
#include "entities/shockwave.h"
#include "entities/slime.h"

/* Une IA à lier à un slime */
class IA {
public:
  enum Difficulty {
    DISABLED, // does nothing
    TOO_EASY, // only moves left and right
    EASY,     // can jump
    NORMAL,   // can double jump, dash, fast return, and will try to dodge
              // shockwave
    HARD,     // attacks
  };

private:
  Difficulty m_difficulty;

public:
  IA(Difficulty d);
  void interact(Slime &s, const Ball &b, const sf::Vector2f &dangerPt,
                const ShockWave &sw);
};
