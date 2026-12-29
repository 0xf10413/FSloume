#pragma once

#include "config.h"
#include <SFML/Graphics.hpp>
#include <array>
#include <map>
#include <optional>

class Input {
public:
  /// Where each finger touches the screen, if it does
  using Fingers = std::array<std::optional<sf::Vector2f>, CG::NB_MAX_FINGERS>;

private:
  std::map<sf::Keyboard::Key, bool> keyDowns;
  Fingers m_fingers;

public:
  Input();

  void process(const sf::Event &e);

  bool isKeyDown(sf::Keyboard::Key i) const;
  const Fingers &getFingers() const;
};
