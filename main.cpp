#include "config.h"
#include "game/sloume_game.h"

int main() {
  // Must be called first, otherwise the config constants are not initialized
#ifdef __ANDROID__
  const sf::Vector2i screen(sf::VideoMode::getDesktopMode().size);
  Config::init({.width = screen.x, .height = screen.y});
#else
  Config::init();
#endif
  SloumeGame game;
  return game.mainLoop();
}
