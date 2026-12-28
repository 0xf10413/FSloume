#pragma once

#include "button.h"
#include "tools/unique_drawable.h"
#include <vector>

/* TODO:
 * add border
 * add border-radius
 */

class Menu : public HeavyMovingEntity {
private:
  const sf::Font &m_font;
  std::vector<Button *> m_buttons;
  sf::Vector2f m_size;
  std::vector<sf::Vector2f> m_sizes;
  sf::Color m_bg_color;

  void updateSprite();
  void rebuildMenu(); // Rebuild the graphics data after adding a button
public:
  Menu(const sf::Font &font, sf::Color bg_color);
  ~Menu();
  void addButton(const std::string &text, sf::Color color,
                 sf::Vector2f margin = {}, sf::Vector2f padding = {});
  void setPosition(float x, float y);

  virtual void draw(sf::RenderTexture &) const override;
  std::string wasIClicked(const sf::Event &event) const;
};
