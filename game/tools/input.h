#ifndef F_INPUT_H
#define F_INPUT_H

#include <SFML/Graphics.hpp>
#include <map>
#include "config.h"

class Input {
private:
  std::map<sf::Keyboard::Key, bool> keyDowns;
  bool touchDowns[CG::NB_MAX_FINGERS];
  sf::Vector2f touchPlaces[CG::NB_MAX_FINGERS];
public:

  Input();

  void process (const sf::Event &e);

  /**
   * @brief Update internal map from a string
   * Given a string (like "UP,DOWN,LEFT"), update as if only these key were pressed.
   * @param s Comma-separated list of keys
   */
  void process (const std::string &s);

  bool isKeyDown (sf::Keyboard::Key i) const;
  bool isTouchDown () const;
  std::vector<sf::Vector2f> whereAreTouch() const;
};


#endif // defined F_INPUT_H
