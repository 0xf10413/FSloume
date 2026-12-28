#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class Button {
private:
  sf::RectangleShape m_background;
  sf::Text m_text;

  sf::Vector2f m_textSize;
  sf::Vector2f m_margin;  // No distinction between left/right and bottom/top
  sf::Vector2f m_padding; // No distinction between left/right and bottom/top

public:
  Button(const sf::Font &font, const std::string &text, sf::Color color,
         sf::Vector2f margin = {}, sf::Vector2f padding = {});
  void draw(sf::RenderTexture &) const;

  void setPosition(float x, float y);
  std::string getTextString() const;
  bool wasIClicked(const sf::Event &event) const;
  sf::Vector2f getTotalSize() const;
};
