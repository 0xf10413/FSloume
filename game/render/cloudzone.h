#pragma once

#include "rc_manager.h"
#include "render/particlegenerator.h"
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>

class Cloud {
private:
  std::shared_ptr<sf::Texture> m_texture;
  sf::Sprite m_sprite;
  float m_x, m_y;
  float m_vx, m_vy;

  void updateSprite();
  friend class CloudZone;
  void setSpeed(float vx, float vy);
  std::unique_ptr<ParticleGenerator> m_snow, m_rain;

public:
  Cloud(const std::string &tex_name);
  void setPosition(float x, float y);
  void draw(sf::RenderTexture &) const;
  void animate(float dt);
  void addSnow();
  void addRain();
  void rmSnow();
  void rmRain();
};

class CloudZone {
private:
  sf::FloatRect m_zone;
  std::vector<Cloud> m_clouds;

public:
  CloudZone(sf::FloatRect zone, size_t how_many);
  void animate(float dt);
  void draw(sf::RenderTexture &w) const;
};
