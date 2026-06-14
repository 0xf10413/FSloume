#include "tools/input.h"
#include <cassert>
#include <ranges>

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

void Input::process(const std::string &s) {
  // Reset all four keys
  keyDowns[sf::Keyboard::Key::Z] = false;
  keyDowns[sf::Keyboard::Key::Q] = false;
  keyDowns[sf::Keyboard::Key::S] = false;
  keyDowns[sf::Keyboard::Key::D] = false;

  std::ranges::lazy_split_view view{s, ","};

  for (const auto &token_view : view) {
    std::string token{4};
    std::ranges::copy(token_view, std::back_inserter(token));

    if (token == "UP")
      keyDowns[sf::Keyboard::Key::Z] = true;
    else if (token == "DOWN")
      keyDowns[sf::Keyboard::Key::S] = true;
    else if (token == "LEFT")
      keyDowns[sf::Keyboard::Key::Q] = true;
    else if (token == "RIGHT")
      keyDowns[sf::Keyboard::Key::D] = true;
    else if (token == "") // Special case corresponding to a no-op
      ;
    else
      throw std::runtime_error("Unrecognized key " + token);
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
