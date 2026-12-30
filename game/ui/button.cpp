#include "button.h"
#include "config.h"
#include "render/colors.h"

Button::Button(const sf::Font &font, const std::string &text, sf::Color color,
               sf::Vector2f margin, sf::Vector2f pad)
    : m_background(), m_text(font, text), m_textSize(), m_margin(margin),
      m_padding(pad) {
  m_text.setCharacterSize(CG::FONT_BASE_SIZE_PX / 2);
  m_text.setFillColor(Colors::MENU_TEXT);
  sf::FloatRect bounds = m_text.getGlobalBounds();
  m_textSize.x = bounds.position.x + bounds.size.x + bounds.position.x;
  m_textSize.y = bounds.position.y + bounds.size.y + bounds.position.y;

  m_background.setSize(m_textSize + m_padding);
  m_background.setFillColor(color);
}

void Button::setPosition(float x, float y) {
  m_background.setPosition(sf::Vector2f(x, y) - m_background.getSize() / 2.f);
  // Whole pixels, otherwise the text is blurry
  const sf::Vector2i corner(sf::Vector2f(x, y) - m_textSize / 2.f);
  m_text.setPosition(sf::Vector2f(corner));
}

void Button::draw(sf::RenderTexture &w) const {
  w.draw(m_background);
  w.draw(m_text);
}

bool Button::wasIClicked(const sf::Event &event) const {
  if (const auto *mouseButton = event.getIf<sf::Event::MouseButtonPressed>())
    return m_background.getGlobalBounds().contains(
        {(float)mouseButton->position.x, (float)mouseButton->position.y});
  else if (const auto *touch = event.getIf<sf::Event::TouchEnded>()) {
    return m_background.getGlobalBounds().contains(
        {(float)touch->position.x, (float)touch->position.y});
  }
  throw std::runtime_error("Called with wrong event type");
}

std::string Button::getTextString() const {
  return m_text.getString().toAnsiString();
}

sf::Vector2f Button::getTotalSize() const {
  return m_textSize + m_margin + m_padding;
}
