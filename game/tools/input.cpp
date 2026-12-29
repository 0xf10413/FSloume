#include "tools/input.h"

Input::Input() : keyDowns(), m_fingers() {
  for (unsigned int i = 0; i < sf::Keyboard::KeyCount; i++) {
    keyDowns[static_cast<sf::Keyboard::Key>(i)] = false;
  }
}

void Input::process(const sf::Event &e) {
  // TODO: ignore fingers > nb_max_finger
  if (const auto *keyPressed = e.getIf<sf::Event::KeyPressed>()) {
    keyDowns[keyPressed->code] = true;
  } else if (const auto *keyReleased = e.getIf<sf::Event::KeyReleased>()) {
    keyDowns[keyReleased->code] = false;
  } else if (const auto *touchBegan = e.getIf<sf::Event::TouchBegan>()) {
    m_fingers[touchBegan->finger] =
        static_cast<sf::Vector2f>(touchBegan->position);
  } else if (const auto *touchEnded = e.getIf<sf::Event::TouchEnded>()) {
    m_fingers[touchEnded->finger].reset();
  } else if (const auto *touchMoved = e.getIf<sf::Event::TouchMoved>()) {
    if (auto &finger = m_fingers[touchMoved->finger])
      finger = static_cast<sf::Vector2f>(touchMoved->position);
  }
}

bool Input::isKeyDown(sf::Keyboard::Key i) const { return keyDowns.at(i); }

const Input::Fingers &Input::getFingers() const { return m_fingers; }
