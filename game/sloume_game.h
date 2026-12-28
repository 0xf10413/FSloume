#pragma once

#include <SFML/Graphics.hpp>
#include <array>

#include "render/particlegenerator.h"
#include "render/world_renderer.h"
#include "sim/world.h"
#include "tools/input.h"
#include "ui/background.h"
#include "ui/counter.h"
#include "ui/menu.h"
#include "ui/target.h"

class SloumeGame : public sf::RenderWindow {
private:
  sf::Clock m_clock;
  std::shared_ptr<sf::Font> m_font;
  Input m_input;
  bool m_reinit, m_full_reinit; // Should everything be repositioned?
  bool m_paused, m_defer_unlock_pause;

  Background m_background;
  World m_world;

  std::unique_ptr<Menu> m_main_menu, m_pause_menu;

  enum GameMode { TITLE, TWO_PLAYERS, ONE_PLAYER, TEST };
  GameMode m_game_mode;

  World::State m_state;

  sf::Time m_game_over_countdown;
  Counter m_lScore, m_rScore;

  std::unique_ptr<sf::Text> m_gameOverText;
  std::array<Target, 10> m_targets;

  ParticleGenerator m_pgenerator;
  WorldRenderer m_renderer;

  void rebuildGame();

public:
  SloumeGame();

  int mainLoop();
};
