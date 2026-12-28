#include "sim/net.h"
#include "config.h"

void Net::setPosition(float x, float y) { m_position = {x, y}; }

sf::FloatRect Net::getBox() const {
  const sf::Vector2f size((float)CG::NET_WIDTH, (float)CG::NET_HEIGHT);
  return {m_position - size / 2.f, size};
}
