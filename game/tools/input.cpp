#include "tools/input.h"
#include <cassert>
#include <boost/algorithm/string.hpp>

Input::Input() : keyDowns(), touchDowns(), touchPlaces()
{
  for (int i = 0; i < sf::Keyboard::KeyCount; i++) keyDowns[i] = false;
  for (size_t i = 0; i < CG::NB_MAX_FINGERS; ++i) touchDowns[i] = false;
}

void Input::process (const sf::Event &e)
{
  // TODO : ignorer les finger > nb_max_finger
  if (e.type == sf::Event::KeyPressed)
    keyDowns[e.key.code] = true;
  else if (e.type == sf::Event::KeyReleased)
    keyDowns[e.key.code] = false;
  else if (e.type == sf::Event::TouchBegan)
  {
    touchPlaces[e.touch.finger].x = (float)e.touch.x;
    touchPlaces[e.touch.finger].y = (float)e.touch.y;
    touchDowns[e.touch.finger] = true;
  }
  else if (e.type == sf::Event::TouchEnded)
  {
    touchDowns[e.touch.finger] = false;
  }
  else if (e.type == sf::Event::TouchMoved)
  {
    touchPlaces[e.touch.finger].x = (float)e.touch.x;
    touchPlaces[e.touch.finger].y = (float)e.touch.y;
  }
}

void Input::process (const std::string &s)
{
  std::vector<std::string> tokens;

  // Reset all four keys
  keyDowns[sf::Keyboard::Z] = false;
  keyDowns[sf::Keyboard::Q] = false;
  keyDowns[sf::Keyboard::S] = false;
  keyDowns[sf::Keyboard::D] = false;

  boost::split(tokens, s, boost::is_any_of(","));
  for (const std::string &token : tokens)
  {
    if (token == "UP")
      keyDowns[sf::Keyboard::Z] = true;
    else if (token == "DOWN")
      keyDowns[sf::Keyboard::S] = true;
    else if (token == "LEFT")
      keyDowns[sf::Keyboard::Q] = true;
    else if (token == "RIGHT")
      keyDowns[sf::Keyboard::D] = true;
    else if (token == "") // Special case corresponding to a no-op
      ;
    else
      throw std::runtime_error("Unrecognized key " + token);
  }
}

bool Input::isKeyDown (int i) const
{
  return keyDowns.at(i);
}

bool Input::isTouchDown () const
{
  return std::find(std::begin(touchDowns), std::end(touchDowns), true) != std::end(touchDowns);
}

std::vector<sf::Vector2f> Input::whereAreTouch() const
{
  size_t i;
  std::vector<sf::Vector2f> touches;
  touches.reserve(3);
  for (i = 0; i < CG::NB_MAX_FINGERS; ++i)
    if (touchDowns[i])
      touches.push_back(touchPlaces[i]);
  return touches;
}

