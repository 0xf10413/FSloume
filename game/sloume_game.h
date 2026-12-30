#pragma once

#include <SFML/Graphics.hpp>
#include <array>

#include "config.h"
#include "render/particlegenerator.h"
#include "render/world_renderer.h"
#include "sim/world.h"
#include "tools/input.h"
#include "ui/background.h"
#include "ui/counter.h"
#include "ui/menu.h"
#include "ui/touch_target.h"

class SloumeGame : public sf::RenderWindow {
private:
  sf::Clock m_clock;
  const sf::Font &m_font;
  Input m_input;
  bool m_new_point, m_new_game; // What should be started?
  bool m_paused, m_defer_unlock_pause;

  Background m_background;
  World m_world;

  std::unique_ptr<Menu> m_main_menu, m_pause_menu;

  enum GameMode { TITLE, TWO_PLAYERS, ONE_PLAYER, DEMO, TEST };
  GameMode m_game_mode;

  World::State m_state;

  sf::Time m_next_point_countdown;
  Counter m_lScore, m_rScore;

  std::unique_ptr<sf::Text> m_pointEndText;
  std::array<TouchTarget, CG::NB_MAX_FINGERS> m_touchTargets;

  ParticleGenerator m_pgenerator;
  ParticleGenerator m_leftDust, m_rightDust;
  WorldRenderer m_renderer;

  void startPoint();
  void updatePointEndText(bool left_won);
  void updateTouchTargets();

public:
  SloumeGame();

  int mainLoop();
};
