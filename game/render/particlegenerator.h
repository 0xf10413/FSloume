#pragma once

#include <SFML/Graphics.hpp>
#include <random>
#include <vector>

struct Particle {
  sf::Vector2f m_speed;
  sf::Time m_lifetime;
  void reset(std::mt19937 &mt);
  void reset(std::mt19937 &mt, sf::Vector2f dir);
  Particle() : m_speed(), m_lifetime(sf::Time::Zero) {};
};

class ParticleGenerator : public sf::Drawable, public sf::Transformable {
private:
  std::vector<Particle> m_particles;
  sf::VertexArray m_vertices;
  const sf::Texture &m_texture;

  int m_length; // Size of a particle (px)
  sf::Vector2f m_emitpt;
  float m_reach;   // See start() (px)
  float m_opacity; // Before the particles fade out, from 0 to 1
  std::mt19937 m_mt;

  enum class Status { STARTED, STOPPING, STOPPED } m_status;

  virtual void draw(sf::RenderTarget &target, sf::RenderStates states) const;

public:
  /// The size of the particles is CG::PARTICLE_LENGTH by default.
  ParticleGenerator(size_t nb_part, const std::string &tex_name);
  ParticleGenerator(size_t nb_part, const std::string &tex_name, int length);
  void setPosition(float x, float y);
  void animate(float dt);

  /// Rain or snow, falling from up to `reach` on both sides of the position.
  void start(float reach);
  /// The stars of a hit: `count` particles burst out around one direction.
  void pulse(sf::Vector2f dir, size_t count);
  /// Generates a burst of particles, starting evenly spaced along the ground up
  /// to `reach` on both sides of the position. They go straight up in the
  /// middle, and lean outward more and more with the distance.
  void splash(float reach, float speed, sf::Color color);
};
