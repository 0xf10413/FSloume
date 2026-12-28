#pragma once

#include <SFML/Graphics.hpp>

class Counter {
private:
  size_t m_count;
  bool m_alignLeft;
  sf::Text m_text;
  float m_x, m_y;

  void updateSprite();

public:
  Counter(const sf::Font &font, size_t init, bool alignLeft);
  Counter(const Counter &) = delete;
  Counter &operator=(const Counter &) = delete;

  void setPosition(float x, float y);
  Counter &operator++();
  void draw(sf::RenderTexture &w) const;
  void reinit();
};
