#include "counter.h"
#include "config.h"
#include <sstream>

Counter::Counter(const sf::Font &font, size_t init, bool alignLeft)
    : m_count(init), m_alignLeft(alignLeft), m_text(font), m_x(0), m_y(0) {
  m_text.setCharacterSize(CG::FONT_BASE_SIZE_PX);
  if (m_alignLeft)
    m_text.setFillColor(sf::Color::Cyan);
  else
    m_text.setFillColor(sf::Color::Red);
  updateSprite();
}

Counter &Counter::operator++() {
  m_count++;
  updateSprite();
  return *this;
}

void Counter::setPosition(float x, float y) {
  m_x = x;
  m_y = y;
  updateSprite();
}

void Counter::reinit() {
  m_count = 0;
  updateSprite();
}

void Counter::updateSprite() {
  std::ostringstream oss;
  oss << m_count;
  m_text.setString(oss.str());
  auto shape = m_text.getLocalBounds();
  if (m_alignLeft) // Position = top left corner
  {
    m_text.setPosition({m_x, m_y - shape.position.y});
  } else // Position = top right corner
  {
    m_text.setPosition(
        {m_x - shape.position.x - shape.size.x, m_y - shape.position.y});
  }
}

void Counter::draw(sf::RenderTexture &w) const { w.draw(m_text); }
