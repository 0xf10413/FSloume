#include "config.h"
#include "game/sloume_game.h"

int main() {
  // Force computation of all .ini-driven values
#ifdef F_CONFIG_ANDROID
  const sf::Vector2u screen = sf::VideoMode::getDesktopMode().size;
  Config(screen.x, screen.y);
#else
  Config();
#endif
  SloumeGame game;
  return game.mainLoop();
}
