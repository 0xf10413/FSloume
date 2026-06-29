#include "game/sloume_game.h"
#include "config.h"

int main ()
{
  Config(); // Force computation of all .ini-driven values
  SloumeGame game;
  return game.mainLoop();
}
