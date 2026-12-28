#include "sloume_game.h"
#include "config.h"
#include "render/colors.h"
#include "tools/controls.h"
#include <cassert>

SloumeGame::SloumeGame()
    : sf::RenderWindow(sf::VideoMode(sf::Vector2u(CG::WIDTH, CG::HEIGHT)),
                       "FSloume"),
      m_clock(), m_font(), m_input(), m_reinit(false), m_full_reinit(false),
      m_paused(false), m_defer_unlock_pause(false), m_background(), m_world({}),
      m_main_menu(nullptr), m_pause_menu(nullptr), m_game_mode(GameMode::TITLE),
      m_state(World::State::PLAYING), m_game_over_countdown(),
      m_lScore(0, true), m_rScore(0, false), m_gameOverText(), m_targets{},
      m_pgenerator(30, "star") {
  setFramerateLimit(60);
  m_font = ResourceManager::getFont("8bitoperator");

  m_game_mode = GameMode::TITLE; // Changer à TITLE pour afficher le menu
  m_gameOverText = std::make_unique<sf::Text>(*m_font);
  m_gameOverText->setCharacterSize(CG::FONT_BASE_SIZE_PX);
  m_gameOverText->setString("YOU failed!");
  m_gameOverText->setPosition(sf::Vector2f(
      CG::WIDTH / 2 - m_gameOverText->getGlobalBounds().position.x -
          m_gameOverText->getGlobalBounds().size.x / 2,
      CG::HEIGHT / 2 - m_gameOverText->getGlobalBounds().position.y -
          m_gameOverText->getGlobalBounds().size.y / 2));
  m_gameOverText->setFillColor(sf::Color::White);

  m_main_menu = std::make_unique<Menu>(*m_font, Colors::MENU_BACKGROUND);
  m_pause_menu = std::make_unique<Menu>(*m_font, Colors::MENU_BACKGROUND);
  sf::Vector2f margins{(float)CG::WIDTH / 20, (float)CG::HEIGHT / 20};
  sf::Vector2f paddings{(float)CG::WIDTH / 40, (float)CG::HEIGHT / 40};

  m_lScore.setFont(m_font.get());
  m_rScore.setFont(m_font.get());

  sf::Color button_color = sf::Color::Green;
  button_color.a = 127;
#ifndef F_CONFIG_ANDROID
  m_main_menu->addButton("Mode deux joueurs", button_color, margins, paddings);
#endif
  m_main_menu->addButton("Mode un joueur", button_color, margins, paddings);
  m_main_menu->addButton("Test", button_color, margins, paddings);
  // m_menu->addButton ("[Mode deux joueurs online]", sf::Color::Green,
  // margins); m_menu->addButton ("[Histoire]", sf::Color::Green, margins);
  m_main_menu->setPosition(CG::WIDTH / 2, CG::HEIGHT / 2);

  m_pause_menu->addButton("Reprendre", button_color, margins, paddings);
  m_pause_menu->addButton("Recommencer", button_color, margins, paddings);
  m_pause_menu->addButton("Menu principal", button_color, margins, paddings);
  m_pause_menu->setPosition(CG::WIDTH / 2, CG::HEIGHT / 2);

  rebuildGame();
}

/* Replace tous les éléments à leurs positions initiales */
void SloumeGame::rebuildGame() {
  World::Settings settings;
  switch (m_game_mode) {
  case GameMode::TITLE:
    settings.leftAI = IA::NORMAL;
    settings.rightAI = IA::HARD;
    break;
  case GameMode::ONE_PLAYER:
    settings.rightAI = IA::EASY;
    break;
  case GameMode::TWO_PLAYERS:
    break;
  case GameMode::TEST:
    settings.endless = true;
    break;
  }
  m_world =
      World(settings, m_state == World::State::LEFT_LOST ? World::Serve::RIGHT
                                                         : World::Serve::LEFT);
  m_state = World::State::PLAYING;

  m_lScore.setPosition(0, 0);
  m_rScore.setPosition(CG::WIDTH, 0);
  if (m_full_reinit) {
    m_lScore.reinit();
    m_rScore.reinit();
    m_full_reinit = false;
  }

  m_reinit = false;
}

int SloumeGame::mainLoop() {
  /* Réinitialiser l'horloge pour éviter de compter le temps de démarrage */
  m_clock.restart();

  // Render texture
  // TODO: remove, along with this class
  sf::RenderTexture renderTexture(getSize());

  // Boucle principale
  while (isOpen()) {
    float eps = m_clock.restart().asSeconds();

    while (const std::optional event = pollEvent()) {
      m_input.process(*event);

      if (event->is<sf::Event::Closed>())
        close();
      if (const auto *keyPressed = event->getIf<sf::Event::KeyPressed>()) {
        if (keyPressed->code == sf::Keyboard::Key::Escape) {
          if (m_paused)
            m_paused = false;
          else if (m_game_mode != GameMode::TITLE)
            m_paused = true;
          else {
            close();
          }
        }
      }
      if (event->is<sf::Event::FocusLost>()) {
        m_paused = true;
      }
      if (event->is<sf::Event::FocusGained>()) {
        if (m_game_mode == GameMode::TITLE)
          m_defer_unlock_pause = true;
      }
      if ((event->is<sf::Event::MouseButtonPressed>() ||
           event->is<sf::Event::TouchEnded>()) &&
          m_game_mode == GameMode::TITLE) {
        std::string click = m_main_menu->wasIClicked(*event);
        if (click == "Mode deux joueurs") {
          m_game_mode = GameMode::TWO_PLAYERS;
          m_reinit = m_full_reinit = true;
        }
        if (click == "Mode un joueur") {
          m_game_mode = GameMode::ONE_PLAYER;
          m_reinit = m_full_reinit = true;
        }
        if (click == "Test") {
          m_game_mode = GameMode::TEST;
          m_reinit = m_full_reinit = true;
        }
      }
      if ((event->is<sf::Event::MouseButtonPressed>() ||
           event->is<sf::Event::TouchEnded>()) &&
          m_paused) {
        std::string click = m_pause_menu->wasIClicked(*event);
        if (click == "Reprendre") {
          m_paused = false;
        }
        if (click == "Recommencer") {
          m_paused = false;
          m_reinit = true;
          m_state = World::State::PLAYING; // The left slime serves
          m_lScore.reinit();
          m_rScore.reinit();
        }
        if (click == "Menu principal") {
          m_paused = false;
          m_game_mode = GameMode::TITLE;
          m_reinit = m_full_reinit = true;
        }
      }
    }

    if (m_reinit) {
      rebuildGame();
      continue;
    }

    /* Branche principale de jeu */
    if (m_state == World::State::PLAYING && !m_paused) {
      m_state = m_world.update(
          readCommand(m_input, true, m_world.getLeftSlime().getPosition()),
          readCommand(m_input, false, m_world.getRightSlime().getPosition()),
          eps);

      for (const World::Hit &hit : m_world.getHits()) {
        m_pgenerator.setPosition(hit.position.x, hit.position.y);
        m_pgenerator.pulse(hit.speed / 200 * hit.offset, sf::Color::White);
      }

      if (m_state != World::State::PLAYING) // Game over ! Mais pour qui ?
      {
        const bool right_lost = m_state == World::State::RIGHT_LOST;
        m_gameOverText->setFillColor(right_lost ? sf::Color::Red
                                                : sf::Color::Blue);
        if (m_game_mode != GameMode::TITLE)
          ++(right_lost ? m_lScore : m_rScore);
        m_game_over_countdown = sf::milliseconds(1000);
      }
    }

    /* Branche de Game Over */
    if (m_state != World::State::PLAYING) {
      m_game_over_countdown -= sf::seconds(eps);
      if (m_game_over_countdown <= sf::Time::Zero)
        m_reinit = true;
    }

    /* Animation des éléments hors pause */
    if (!m_paused) {
      m_background.animate(eps);
      m_pgenerator.animate(eps);
    }

    /* Placement des mires */
    const std::vector<sf::Vector2f> touches = m_input.whereAreTouch();
    assert(touches.size() <= m_targets.size());
    for (size_t i = 0; i < touches.size(); ++i)
      m_targets[i].setPosition(touches[i].x, touches[i].y);
    for (size_t i = touches.size(); i < m_targets.size(); ++i)
      m_targets[i].hide();

    // Affichage
    clear();
    renderTexture.clear();

    m_background.draw(renderTexture);
    const sf::Vector2f ball = m_world.getBall().getPosition();
    m_renderer.draw(renderTexture, m_world.getLeftSlime(), ball);
    m_renderer.draw(renderTexture, m_world.getRightSlime(), ball);
    m_renderer.draw(renderTexture, m_world.getNet());
    m_renderer.draw(renderTexture, m_world.getBall());
    m_renderer.draw(renderTexture, m_world.getLeftShockwave());
    m_renderer.draw(renderTexture, m_world.getRightShockwave());
    renderTexture.draw(m_pgenerator);

    if (m_game_mode == GameMode::TITLE)
      m_main_menu->draw(renderTexture);
    else {
      m_lScore.draw(renderTexture);
      m_rScore.draw(renderTexture);
      if (m_state != World::State::PLAYING)
        renderTexture.draw(*m_gameOverText);
    }

    if (m_defer_unlock_pause)
      m_defer_unlock_pause = m_paused = false;
    if (m_paused && (m_game_mode != GameMode::TITLE))
      m_pause_menu->draw(renderTexture);

    for (auto &target : m_targets)
      target.draw(renderTexture);
    // if (m_game_mode != GameMode::TEST)
    m_renderer.drawDangerPoint(renderTexture, m_world.getDangerPoint());

    renderTexture.display();
    draw(sf::Sprite(renderTexture.getTexture()));
    display();
  }
  return EXIT_SUCCESS;
}
