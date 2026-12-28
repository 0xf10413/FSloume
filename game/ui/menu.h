#pragma once

#include "button.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

/* TODO:
 * add border
 * add border-radius
 */

class Menu {
private:
  sf::RectangleShape m_background;
  float m_x, m_y;
  const sf::Font &m_font;
  std::vector<Button *> m_buttons;
  sf::Vector2f m_size;
  std::vector<sf::Vector2f> m_sizes;

  void updatePositions();
  void updateSizes();

public:
  Menu(const sf::Font &font, sf::Color bg_color);
  ~Menu();
  void addButton(const std::string &text, sf::Color color,
                 sf::Vector2f margin = {}, sf::Vector2f padding = {});
  void setPosition(float x, float y);

  void draw(sf::RenderTexture &) const;
  std::string wasIClicked(const sf::Event &event) const;
};
