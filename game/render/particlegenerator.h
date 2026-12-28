#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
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
  std::shared_ptr<sf::Texture> m_texture;

  int m_length; // Size of a particle (px)
  sf::Vector2f m_emitpt;
  std::mt19937 m_mt;

  enum class Status { STARTED, PULSING, STOPPING, STOPPED } m_status;

  virtual void draw(sf::RenderTarget &target, sf::RenderStates states) const;

public:
  /// The size of the particles is CG::PARTICLE_LENGTH by default.
  ParticleGenerator(size_t nb_part, const std::string &tex_name);
  ParticleGenerator(size_t nb_part, const std::string &tex_name, int length);
  void setPosition(float x, float y);
  void animate(float dt);

  void start();
  void pulse(sf::Vector2f dir,
             sf::Color); // Generate a burst of particles in one direction
  /// Generates a burst of particles, starting evenly spaced along the ground up
  /// to `reach` on both sides of the position. They go straight up in the
  /// middle, and lean outward more and more with the distance.
  void splash(float reach, float speed, sf::Color color);
  void stop(bool full_stop = false); // Stop abruptly or gradually?
};
