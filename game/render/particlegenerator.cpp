#include "render/particlegenerator.h"
#include "config.h"
#include "rc_manager.h"
#include <SFML/Graphics/CoordinateType.hpp>
#include <algorithm>
#include <complex>
#include <iostream>
#include <ostream>

/*******************/

ParticleGenerator::ParticleGenerator(size_t nb_part,
                                     const std::string &tex_name)
    : ParticleGenerator(nb_part, tex_name, CG::PARTICLE_LENGTH) {}

ParticleGenerator::ParticleGenerator(size_t nb_part,
                                     const std::string &tex_name, int length)
    : m_particles(nb_part),
      m_vertices(sf::PrimitiveType::Triangles, 6 * nb_part),
      m_texture(ResourceManager::getTexture(tex_name)), m_length(length),
      m_emitpt(), m_reach(0), m_mt(std::random_device()()),
      m_status(Status::STOPPED) {
  sf::Vector2u size = m_texture.getSize();
  for (size_t i = 0; i < nb_part; ++i) {
    sf::Vertex *triangles = &m_vertices[6 * i];

    /* Lower triangle */
    triangles[0].texCoords = sf::Vector2f(0, size.y);
    triangles[1].texCoords = sf::Vector2f(size.x, size.y);
    triangles[2].texCoords = sf::Vector2f(0, 0);

    /* Upper triangle */
    triangles[3].texCoords = sf::Vector2f(size.x, size.y);
    triangles[4].texCoords = sf::Vector2f(size.x, 0);
    triangles[5].texCoords = sf::Vector2f(0, 0);
  }
}

namespace {
/* Draw the square of side `length` centered on `at`, using vertex array `v` */
void drawSquareTriangle(sf::Vertex *v, sf::Vector2f at, int length) {
  v[0].position = at + sf::Vector2f(-length / 2, length / 2);
  v[1].position = at + sf::Vector2f(length / 2, length / 2);
  v[2].position = at + sf::Vector2f(-length / 2, -length / 2);
  v[3].position = at + sf::Vector2f(length / 2, length / 2);
  v[4].position = at + sf::Vector2f(length / 2, -length / 2);
  v[5].position = at + sf::Vector2f(-length / 2, -length / 2);
}

/* Spread `count` particles evenly, from -1 (left end) to 1 (right end) */
float sideRatio(size_t i, size_t count) { return (2.f * i + 1) / count - 1; }
} // namespace

void Particle::reset(std::mt19937 &mt) {
  static std::uniform_real_distribution<float> distr_vx(-40, 40);
  static std::uniform_real_distribution<float> distr_vy(-40, 40);
  static std::uniform_real_distribution<float> distr_lifetime(-.1, 2);

  m_speed = {distr_vx(mt), distr_vy(mt)};
  m_lifetime = sf::seconds(distr_lifetime(mt));
}

void Particle::reset(std::mt19937 &mt, sf::Vector2f dir) {
  static std::uniform_real_distribution<float> distr_v(1, 2);
  static std::uniform_real_distribution<float> distr_theta(-M_PI / 2, M_PI / 2);
  static std::uniform_real_distribution<float> distr_lifetime(-.1, .5);

  sf::Vector2f speed = distr_v(mt) * dir;
  float theta = distr_theta(mt);
  m_speed = sf::Vector2f(speed.x * cos(theta) - speed.y * sin(theta),
                         speed.x * sin(theta) + speed.y * cos(theta));

  m_lifetime = sf::seconds(distr_lifetime(mt));
}

void ParticleGenerator::animate(float dt) {
  for (size_t i = 0; i < m_particles.size(); ++i) {
    if (m_particles[i].m_lifetime <= sf::Time::Zero ||
        m_status == Status::STOPPED) {
      if (m_status == Status::STARTED) {
        m_particles[i].reset(m_mt);
        drawSquareTriangle(
            &m_vertices[6 * i],
            m_emitpt +
                sf::Vector2f(sideRatio(i, m_particles.size()) * m_reach, 0),
            m_length);
      } else
        for (int j = 0; j < 6; ++j)
          m_vertices[6 * i + j].color.a = 0;
    }
    for (int j = 0; j < 6; ++j) {
      sf::Vertex &vertex = m_vertices[6 * i + j];
      vertex.position += m_particles[i].m_speed * dt;
      if (m_status == Status::STARTED) {
        const float slime_top = CG::HEIGHT - CG::SLIME_HEIGHT;
        const float ratio =
            (slime_top - vertex.position.y) / (slime_top - m_emitpt.y);
        vertex.color.a =
            255 * CG::PRECIPITATION_OPACITY * std::clamp(ratio, 0.f, 1.f);
      }
    }
    m_particles[i].m_lifetime -= sf::seconds(dt);
    m_particles[i].m_speed.y += CG::GRAVITY * dt;
  }
}

void ParticleGenerator::setPosition(float x, float y) { m_emitpt = {x, y}; }

void ParticleGenerator::draw(sf::RenderTarget &target,
                             sf::RenderStates states) const {
  if (m_status == Status::STOPPED)
    return;
  states.transform *= getTransform();
  states.texture = &m_texture;
  target.draw(m_vertices, states);
}

void ParticleGenerator::start(float reach) {
  m_reach = reach;
  m_status = Status::STARTED;
}

void ParticleGenerator::pulse(sf::Vector2f dir, sf::Color color) {
  for (size_t i = 0; i < m_particles.size(); ++i) {
    if (m_particles[i].m_lifetime <= sf::Time::Zero) {
      m_particles[i].reset(m_mt, dir);
      drawSquareTriangle(&m_vertices[6 * i], m_emitpt, m_length);
      for (int j = 0; j < 6; ++j) {
        m_vertices[6 * i + j].color = color;
        m_vertices[6 * i + j].color.a = 100;
      }
    }
  }
  m_status = Status::STOPPING;
}

void ParticleGenerator::splash(float reach, float speed, sf::Color color) {
  std::uniform_real_distribution<float> distr_v(1, 1.5);
  std::uniform_real_distribution<float> distr_lifetime(.25, .5);
  const sf::Angle max_lean = sf::degrees(75);

  for (size_t i = 0; i < m_particles.size(); ++i) {
    const float ratio = sideRatio(i, m_particles.size());

    m_particles[i].m_speed =
        sf::Vector2f(0, -speed * distr_v(m_mt)).rotatedBy(ratio * max_lean);
    m_particles[i].m_lifetime = sf::seconds(distr_lifetime(m_mt));
    drawSquareTriangle(&m_vertices[6 * i],
                       m_emitpt + sf::Vector2f(ratio * reach, 0), m_length);
    for (int j = 0; j < 6; ++j)
      m_vertices[6 * i + j].color = color;
  }
  m_status = Status::STOPPING;
}
