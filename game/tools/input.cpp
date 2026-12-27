#include "tools/input.h"
#include <algorithm>

Input::Input() : keyDowns(), touchDowns(), touchPlaces() {
  for (unsigned int i = 0; i < sf::Keyboard::KeyCount; i++) {
    keyDowns[static_cast<sf::Keyboard::Key>(i)] = false;
  }

  for (size_t i = 0; i < CG::NB_MAX_FINGERS; ++i) {
    touchDowns[i] = false;
  }
}

void Input::process(const sf::Event &e) {
  // TODO : ignorer les finger > nb_max_finger
  if (const auto *keyPressed = e.getIf<sf::Event::KeyPressed>()) {
    keyDowns[keyPressed->code] = true;
  } else if (const auto *keyReleased = e.getIf<sf::Event::KeyReleased>()) {
    keyDowns[keyReleased->code] = false;
  } else if (const auto *touchBegan = e.getIf<sf::Event::TouchBegan>()) {
    touchPlaces[touchBegan->finger] =
        static_cast<sf::Vector2f>(touchBegan->position);
    touchDowns[touchBegan->finger] = true;
  } else if (const auto *touchEnded = e.getIf<sf::Event::TouchEnded>()) {
    touchDowns[touchEnded->finger] = false;
  } else if (const auto *touchMoved = e.getIf<sf::Event::TouchMoved>()) {
    touchPlaces[touchMoved->finger] =
        static_cast<sf::Vector2f>(touchMoved->position);
  }
}

bool Input::isKeyDown(sf::Keyboard::Key i) const { return keyDowns.at(i); }

bool Input::isTouchDown() const {
  return std::find(std::begin(touchDowns), std::end(touchDowns), true) !=
         std::end(touchDowns);
}

std::vector<sf::Vector2f> Input::whereAreTouch() const {
  size_t i;
  std::vector<sf::Vector2f> touches;
  touches.reserve(3);
  for (i = 0; i < CG::NB_MAX_FINGERS; ++i)
    if (touchDowns[i])
      touches.push_back(touchPlaces[i]);
  return touches;
}
