#pragma once

#include "config.h"
#include <SFML/Graphics.hpp>
#include <map>

class Input {
private:
  std::map<sf::Keyboard::Key, bool> keyDowns;
  bool touchDowns[CG::NB_MAX_FINGERS];
  sf::Vector2f touchPlaces[CG::NB_MAX_FINGERS];

public:
  Input();

  void process(const sf::Event &e);

  bool isKeyDown(sf::Keyboard::Key i) const;
  bool isTouchDown() const;
  std::vector<sf::Vector2f> whereAreTouch() const;
};
