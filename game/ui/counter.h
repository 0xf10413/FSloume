#pragma once

#include "tools/unique_drawable.h"

class Counter : public MovingEntity {
private:
  size_t m_count;
  bool m_alignLeft;
  const sf::Font *m_font;
  sf::Text m_text;

  void updateSprite();

public:
  Counter(size_t init, bool alignLeft);
  Counter(const Counter &) = delete;
  Counter &operator=(const Counter &) = delete;

  void setFont(const sf::Font *font);

  void setPosition(float x, float y);
  Counter &operator++();
  virtual void draw(sf::RenderTexture &w) const override;
  void reinit();
};
