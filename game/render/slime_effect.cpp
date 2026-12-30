#include "render/slime_effect.h"
#include "config.h"
#include <array>
#include <cmath>

SlimeEffect::SlimeEffect()
    : m_position(), m_diving(false), m_doubleJumping(false), m_height(1),
      m_lean(0), m_windLines(), m_distance(0), m_ringPosition(),
      m_ringLifetime(0), m_mt(std::random_device()()) {}

void SlimeEffect::animate(const Slime &slime, float dt) {
  const sf::Vector2f speed = slime.getSpeed();
  const sf::Vector2f moved = slime.getPosition() - m_position;
  m_position = slime.getPosition();

  // Without diving, a slime never falls that fast. A slime that is blocked, or
  // whose point is over, keeps its speed but does not move.
  const bool diving = speed.y >= 2 * CG::SLIME_JUMP_SPEED && moved.y > 0;
  const bool dashing =
      !diving && std::abs(speed.x) > CG::SLIME_HORIZONTAL_SPEED && moved.x != 0;

  /* Air ring, where the slime pushes off for a double jump */
  m_ringLifetime -= dt;
  if (slime.isDoubleJumping() && !m_doubleJumping) {
    m_ringPosition = m_position - moved;
    m_ringLifetime = CG::AIR_RING_DURATION;
  }
  m_doubleJumping = slime.isDoubleJumping();

  /* Stretched vertically by a dive or by the start of a double jump, and
   * forward by a dash */
  float height = 1, lean = 0;
  if (diving || m_ringLifetime > CG::AIR_RING_DURATION * 2 / 3)
    height += CG::SLIME_MAX_DEFORMATION;
  else if (dashing) {
    height -= CG::SLIME_MAX_DEFORMATION / 2;
    lean = std::copysign(CG::SLIME_MAX_DEFORMATION, speed.x);
  }
  const float ratio = 1 - std::exp(-dt / CG::SLIME_DEFORMATION_DURATION);
  m_height += (height - m_height) * ratio;
  m_lean += (lean - m_lean) * ratio;

  /* Squashed when it lands from a dive */
  if (m_diving && slime.getOnGround())
    m_height = 1 - CG::SLIME_MAX_DEFORMATION;
  m_diving = diving;

  /* Wind lines */
  for (WindLine &line : m_windLines)
    line.lifetime -= dt;
  std::erase_if(m_windLines,
                [](const WindLine &line) { return line.lifetime <= 0; });
  if (diving || dashing) {
    const sf::Vector2f forward =
        diving ? sf::Vector2f(0, 1)
               : sf::Vector2f(std::copysign(1.f, speed.x), 0);
    m_distance += moved.length();
    while (m_distance >= CG::WIND_LINE_GAP) {
      m_distance -= CG::WIND_LINE_GAP;
      addWindLine(m_position - moved.normalized() * m_distance, forward);
    }
  }
}

void SlimeEffect::addWindLine(sf::Vector2f position, sf::Vector2f forward) {
  const bool diving = forward.y > 0;
  const float radius = CG::SLIME_HEIGHT, thickness = CG::WIND_LINE_THICKNESS;

  // From a random point of the edge, at the back of the slime
  const sf::Vector2f across = diving ? sf::Vector2f(1, 0) : sf::Vector2f(0, -1);
  const float offset =
      std::uniform_real_distribution<float>(diving ? -1 : 0, 1)(m_mt);
  const sf::Vector2f start =
      position +
      radius * (offset * across - std::sqrt(1 - offset * offset) * forward);
  const float length = std::uniform_real_distribution<float>(
      CG::WIND_LINE_LENGTH / 2, CG::WIND_LINE_LENGTH)(m_mt);
  const sf::Vector2f end = start - length * forward;

  if (diving) // Pointed, and closing in above the slime
    m_windLines.push_back({start, end - radius * offset / 2 * across,
                           thickness * across, sf::Vector2f(),
                           CG::WIND_LINE_DURATION});
  else
    m_windLines.push_back({start, end, thickness / 2 * across,
                           thickness / 2 * across, CG::WIND_LINE_DURATION});
}

void SlimeEffect::draw(sf::RenderTarget &target,
                       sf::RenderStates states) const {
  /* Wind lines shrink and fade */
  for (const WindLine &line : m_windLines) {
    const float ratio = line.lifetime / CG::WIND_LINE_DURATION;
    const sf::Color color(255, 255, 255, 255 * ratio);
    const sf::Vector2f end = line.start + (line.end - line.start) * ratio;
    const std::array<sf::Vertex, 4> strip{{{line.start - line.startSide, color},
                                           {line.start + line.startSide, color},
                                           {end - line.endSide, color},
                                           {end + line.endSide, color}}};
    target.draw(strip.data(), strip.size(), sf::PrimitiveType::TriangleStrip,
                states);
  }

  /* The air ring widens, goes down, gets thinner and fades */
  if (m_ringLifetime > 0) {
    const float ratio = m_ringLifetime / CG::AIR_RING_DURATION;
    const float growth = 1 - ratio * ratio;
    const float radius = CG::AIR_RING_RADIUS * (1 + 2 * growth) / 3;
    const float thickness = CG::AIR_RING_RADIUS * ratio / 15;
    const sf::Vector2f center =
        m_ringPosition + sf::Vector2f(0, CG::AIR_RING_RADIUS * growth / 7);
    const sf::Color color(255, 255, 255, 255 * ratio);

    sf::VertexArray strip(sf::PrimitiveType::TriangleStrip);
    for (int angle = 0; angle <= 360; angle += 9) {
      const sf::Vector2f side(1, sf::degrees(angle));
      const sf::Vector2f edge =
          center + side.componentWiseMul({radius, radius / 5});
      strip.append({edge - side * (thickness / 2), color});
      strip.append({edge + side * (thickness / 2), color});
    }
    target.draw(strip, states);
  }
}

sf::Transform SlimeEffect::getTransform() const {
  // The middle of the flat side does not move, and the volume does not change
  return sf::Transform()
      .translate(m_position)
      .combine({1 / std::sqrt(m_height), -m_lean, 0, 0, m_height, 0, 0, 0, 1})
      .translate(-m_position);
}
