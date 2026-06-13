#include "game/game.h"
#include "game/config.h"

int main ()
{
  Config(); // Force computation of all .ini-driven values
  FGame game;
  return game.mainLoop();
}
