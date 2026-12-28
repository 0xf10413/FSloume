#pragma once

#include "rc_manager.h"
#include "render/particlegenerator.h"
#include "tools/unique_drawable.h"

class Cloud : public MovingEntity {
private:
  float m_vx, m_vy;

  void updateSprite();
  friend class CloudZone;
  void setSpeed(float vx, float vy);
  std::unique_ptr<ParticleGenerator> m_snow, m_rain;

public:
  Cloud(const std::string &tex_name);
  void setPosition(float x, float y);
  virtual void draw(sf::RenderTexture &) const override;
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
