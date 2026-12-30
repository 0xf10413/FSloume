#include "sloume_game.h"
#include "config.h"
#include "render/colors.h"
#include "tools/controls.h"
#include <algorithm>

SloumeGame::SloumeGame()
    : sf::RenderWindow(sf::VideoMode(sf::Vector2u(CG::WIDTH, CG::HEIGHT)),
                       "FSloume"),
      m_clock(), m_font(ResourceManager::getFont("8bitoperator")), m_input(),
      m_new_point(false), m_new_game(false), m_paused(false),
      m_defer_unlock_pause(false), m_background(), m_world({}),
      m_main_menu(nullptr), m_pause_menu(nullptr), m_game_mode(GameMode::TITLE),
      m_state(World::State::PLAYING), m_next_point_countdown(),
      m_lScore(m_font, 0, true), m_rScore(m_font, 0, false), m_pointEndText(),
      m_touchTargets{}, m_pgenerator(CG::STAR_MAX_COUNT, "star"),
      m_leftDust(50, "dust", CG::DUST_LENGTH),
      m_rightDust(50, "dust", CG::DUST_LENGTH) {
  setFramerateLimit(60);

  m_game_mode = GameMode::TITLE; // Start on the main menu
  m_pointEndText = std::make_unique<sf::Text>(m_font);
  m_pointEndText->setCharacterSize(CG::FONT_BASE_SIZE_PX);
  m_pointEndText->setOutlineColor(sf::Color::Black);
  m_pointEndText->setOutlineThickness(CG::TEXT_OUTLINE);
  m_pointEndText->setPosition(sf::Vector2f(CG::WIDTH / 2, CG::HEIGHT / 2));

  m_main_menu = std::make_unique<Menu>(m_font, Colors::MENU_BACKGROUND);
  m_pause_menu = std::make_unique<Menu>(m_font, Colors::MENU_BACKGROUND);
  sf::Vector2f margins{(float)CG::WIDTH / 20, (float)CG::HEIGHT / 20};
  sf::Vector2f paddings{(float)CG::WIDTH / 40, (float)CG::HEIGHT / 40};

  sf::Color button_color = sf::Color::Green;
  button_color.a = 127;
#ifndef __ANDROID__
  m_main_menu->addButton("Two players", button_color, margins, paddings);
#endif
  m_main_menu->addButton("One player", button_color, margins, paddings);
  m_main_menu->addButton("Demo", button_color, margins, paddings);
  m_main_menu->addButton("Test", button_color, margins, paddings);
  // m_menu->addButton ("[Two players online]", sf::Color::Green,
  // margins); m_menu->addButton ("[Story]", sf::Color::Green, margins);
  m_main_menu->setPosition(CG::WIDTH / 2, CG::HEIGHT / 2);

  m_pause_menu->addButton("Resume", button_color, margins, paddings);
  m_pause_menu->addButton("Restart", button_color, margins, paddings);
  m_pause_menu->addButton("Main menu", button_color, margins, paddings);
  m_pause_menu->setPosition(CG::WIDTH / 2, CG::HEIGHT / 2);

  startPoint();
}

/* Start a new point, and a new game if requested */
void SloumeGame::startPoint() {
  if (m_new_game) {
    m_state = World::State::PLAYING; // No previous point: the left slime serves
    m_lScore.reinit();
    m_rScore.reinit();
    m_new_game = false;
  }

  World::Settings settings;
  switch (m_game_mode) {
  case GameMode::TITLE:
  case GameMode::DEMO:
    settings.leftAI = AI::NORMAL;
    settings.rightAI = AI::HARD;
    break;
  case GameMode::ONE_PLAYER:
    settings.rightAI = AI::EASY;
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
  m_renderer.resetEffects();

  m_lScore.setPosition(0, 0);
  m_rScore.setPosition(CG::WIDTH, 0);

  m_new_point = false;
}

/* Tell who won the point, in the color of the winner */
void SloumeGame::updatePointEndText(bool left_won) {
  if (m_game_mode == GameMode::ONE_PLAYER) // The player is the left slime
    m_pointEndText->setString(left_won ? "You win!" : "You lose!");
  else
    m_pointEndText->setString(left_won ? "Left wins!" : "Right wins!");
  m_pointEndText->setFillColor(left_won ? sf::Color::Cyan : sf::Color::Magenta);
  // Whole pixels, otherwise the text is blurry
  const sf::Vector2i center(m_pointEndText->getLocalBounds().getCenter());
  m_pointEndText->setOrigin(sf::Vector2f(center));
}

void SloumeGame::updateTouchTargets() {
  FingerCommands commands{};
  if (!m_paused && m_game_mode != GameMode::TITLE &&
      m_game_mode != GameMode::DEMO)
    commands =
        readFingerCommands(m_input, m_world.getLeftSlime().getPosition());

  const Input::Fingers &fingers = m_input.getFingers();
  for (size_t i = 0; i < fingers.size(); ++i)
    m_touchTargets[i].update(fingers[i], commands[i]);
}

int SloumeGame::mainLoop() {
  /* Reset the clock so that startup time is not counted */
  m_clock.restart();

  // Render texture
  // TODO: remove, along with this class
  sf::RenderTexture renderTexture(getSize());

  // Main loop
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
        if (click == "Two players") {
          m_game_mode = GameMode::TWO_PLAYERS;
          m_new_point = m_new_game = true;
        }
        if (click == "One player") {
          m_game_mode = GameMode::ONE_PLAYER;
          m_new_point = m_new_game = true;
        }
        if (click == "Demo") {
          m_game_mode = GameMode::DEMO;
          m_new_point = m_new_game = true;
        }
        if (click == "Test") {
          m_game_mode = GameMode::TEST;
          m_new_point = m_new_game = true;
        }
      }
      if ((event->is<sf::Event::MouseButtonPressed>() ||
           event->is<sf::Event::TouchEnded>()) &&
          m_paused) {
        std::string click = m_pause_menu->wasIClicked(*event);
        if (click == "Resume") {
          m_paused = false;
        }
        if (click == "Restart") {
          m_paused = false;
          m_new_point = m_new_game = true;
        }
        if (click == "Main menu") {
          m_paused = false;
          m_game_mode = GameMode::TITLE;
          m_new_point = m_new_game = true;
        }
      }
    }

    if (m_new_point) {
      startPoint();
      continue;
    }

    /* The point is being played */
    if (m_state == World::State::PLAYING && !m_paused) {
      m_state = m_world.update(
          readCommand(m_input, true, m_world.getLeftSlime().getPosition()),
          readCommand(m_input, false, m_world.getRightSlime().getPosition()),
          eps);

      for (const World::Hit &hit : m_world.getHits()) {
        m_pgenerator.setPosition(hit.position.x, hit.position.y);
        m_pgenerator.pulse(
            hit.speed / 200 * (CG::SLIME_HEIGHT + CG::BALL_RADIUS) * hit.normal,
            CG::STAR_MAX_COUNT * std::min(hit.speed / CG::STAR_MAX_SPEED, 1.f));
      }
      for (const World::GroundPoundLanding &landing :
           m_world.getGroundPoundLandings()) {
        ParticleGenerator &dust = landing.isLeft ? m_leftDust : m_rightDust;
        dust.setPosition(landing.position.x, landing.position.y);
        dust.splash(CG::DUST_REACH, CG::DUST_SPEED,
                    landing.isLeft ? sf::Color::Cyan : sf::Color::Magenta);
      }

      if (m_state != World::State::PLAYING) // The point just ended
      {
        const bool left_won = m_state == World::State::RIGHT_LOST;
        updatePointEndText(left_won);
        if (m_game_mode != GameMode::TITLE)
          ++(left_won ? m_lScore : m_rScore);
        m_next_point_countdown = sf::milliseconds(1000);
      }
    }

    /* Wait before the next point */
    if (m_state != World::State::PLAYING && !m_paused) {
      m_next_point_countdown -= sf::seconds(eps);
      if (m_next_point_countdown <= sf::Time::Zero)
        m_new_point = true;
    }

    /* Animate elements when not paused */
    if (!m_paused) {
      m_background.animate(eps);
      m_pgenerator.animate(eps);
      m_leftDust.animate(eps);
      m_rightDust.animate(eps);
      m_renderer.animate(m_world, eps);
    }

    updateTouchTargets();

    // Rendering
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
    m_renderer.drawDangerPoint(renderTexture, m_world.getDangerPoint());
    renderTexture.draw(m_pgenerator);
    renderTexture.draw(m_leftDust);
    renderTexture.draw(m_rightDust);

    if (m_game_mode == GameMode::TITLE)
      m_main_menu->draw(renderTexture);
    else {
      m_lScore.draw(renderTexture);
      m_rScore.draw(renderTexture);
      // Not under the pause menu, which is at the same place
      if (m_state != World::State::PLAYING && !m_paused)
        renderTexture.draw(*m_pointEndText);
    }

    if (m_defer_unlock_pause)
      m_defer_unlock_pause = m_paused = false;
    if (m_paused && (m_game_mode != GameMode::TITLE))
      m_pause_menu->draw(renderTexture);

    for (auto &touchTarget : m_touchTargets)
      touchTarget.draw(renderTexture);

    renderTexture.display();
    draw(sf::Sprite(renderTexture.getTexture()));
    display();
  }
  return EXIT_SUCCESS;
}
