#pragma once

#include "sim/command.h"
#include <SFML/Graphics.hpp>
#include <memory>
#include <optional>

/* Shows where a finger touches the screen and what it commands, on Android */
class TouchTarget {
private:
  std::shared_ptr<sf::Texture> m_ringTexture, m_arrowTexture;
  sf::Sprite m_ring, m_arrow;
  bool m_hasRing, m_hasArrow;

public:
  TouchTarget();
  void draw(sf::RenderTexture &w) const;

  /// @param finger Where the finger is, if it touches the screen
  /// @param command What this finger asks for: at most one direction
  void update(std::optional<sf::Vector2f> finger, const Command &command);
};
