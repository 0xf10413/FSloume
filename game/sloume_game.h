#pragma once

#include <SFML/Graphics.hpp>
#include <array>

#include "entities/ball.h"
#include "entities/net.h"
#include "entities/particlegenerator.h"
#include "entities/shockwave.h"
#include "entities/slime.h"
#include "render/world_renderer.h"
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
  bool m_reinit, m_full_reinit; // Faut-il tout replacer ?
  bool m_paused, m_defer_unlock_pause;

  Background m_background;
  Slime m_bSlime, m_rSlime;
  Ball m_ball;
  Net m_net;

  std::unique_ptr<Menu> m_main_menu, m_pause_menu;

  enum GameMode { TITLE, TWO_PLAYERS, ONE_PLAYER, TEST };
  GameMode m_game_mode;

  enum BranchMode { PLAYING, BLUE_LOST, RED_LOST };
  BranchMode m_branch_mode;

  sf::Time m_game_over_countdown;
  Counter m_lScore, m_rScore;

  std::unique_ptr<sf::Text> m_gameOverText;
  std::array<Target, 10> m_targets;

  sf::Vector2f m_dangerpt;
  ShockWave m_shockwaves[2];
  ParticleGenerator m_pgenerator;
  WorldRenderer m_renderer;

  void collide(float dt,
               bool fake = false); // Calcul des collisions et des vitesses
  void rebuildGame();

public:
  SloumeGame();

  int mainLoop();
};
