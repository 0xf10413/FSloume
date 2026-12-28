#include "config.h"
#include "game/sloume_game.h"

int main() {
  // Must be called first, otherwise the config constants are not initialized
#ifdef F_CONFIG_ANDROID
  const sf::Vector2u screen = sf::VideoMode::getDesktopMode().size;
  Config::init(screen.x, screen.y);
#else
  Config::init();
#endif
  SloumeGame game;
  return game.mainLoop();
}
