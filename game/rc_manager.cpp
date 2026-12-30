#include "rc_manager.h"
#include "config.h"
#include "rc.h"
#include "render/colors.h"
#include <SFML/Graphics/Image.hpp>
#include <algorithm>
#include <cstdlib>
#include <sstream>
#include <stdexcept>

namespace {
// Makes the pixels outside of the largest disc fitting in the rectangular
// image invisible, and optionally colors an extra border
void makeADisk(sf::Image &img, int outline = 0,
               sf::Color outline_color = sf::Color(0, 0, 0, 127)) {
  int R = img.getSize().x / 2; // Radius of the large disc
  int r = R - outline;         // Inner radius of the ring
  for (int i = 0; i < 2 * R; i++)
    for (int j = 0; j < 2 * R; j++) {
      int ii = i - R;
      int jj = j - R;
      if (ii * ii + jj * jj > R * R)
        img.setPixel(sf::Vector2u(i, j), sf::Color(0, 0, 0, 0));
      else if (ii * ii + jj * jj > r * r)
        img.setPixel(sf::Vector2u(i, j), outline_color);
    }
}

// Is `a` a prefix of `b`?
// Source:
// https://stackoverflow.com/questions/7913835/check-if-one-string-is-a-prefix-of-another
bool isPrefix(const std::string &a, const std::string &b) {
  auto res = std::mismatch(a.begin(), a.end(), b.begin());
  return res.first == a.end();
}
} // namespace

ResourceStream::ResourceStream(const char *resource[], size_t resource_size)
    : m_resource(), m_resource_sizes(), m_cur_byte(0),
      m_total_size(resource_size) {
  for (std::size_t i = 0; resource[i] != nullptr; ++i) {
    m_resource.push_back(resource[i]);
    m_resource_sizes.push_back(RC_MAX_BYTES_PER_ARRAY);
  }
  m_resource_sizes.back() = resource_size % RC_MAX_BYTES_PER_ARRAY;
}

std::optional<std::size_t> ResourceStream::read(void *data, std::size_t size) {
  std::size_t to = std::min(size, *m_total_size - *m_cur_byte);
  for (std::size_t i = 0; i < to; ++i, ++*m_cur_byte)
    static_cast<char *>(data)[i] =
        m_resource[*m_cur_byte / RC_MAX_BYTES_PER_ARRAY]
                  [*m_cur_byte % RC_MAX_BYTES_PER_ARRAY];
  return to;
}

std::optional<std::size_t> ResourceStream::seek(std::size_t position) {
  return m_cur_byte = std::min(position, *m_total_size - 1);
}

std::optional<std::size_t> ResourceStream::tell() { return m_cur_byte; }

std::optional<std::size_t> ResourceStream::getSize() { return m_total_size; }

std::shared_ptr<sf::Texture>
ResourceManager::getTexture(const std::string &name) {
  auto iter = m_cache.find(name);
  if (iter != m_cache.end())
    return iter->second;

  /* Not cached yet */
  sf::Image buffer;
  if (name == "rSlime" || name == "bSlime") {
    bool m_alignLeft = name == "bSlime";
    // Draw the characteristic semicircular shape
    // Any pixel farther than width/2 from the bottom center point is
    // transparent.
    buffer = sf::Image(sf::Vector2u(CG::SLIME_WIDTH, CG::SLIME_HEIGHT),
                       m_alignLeft ? sf::Color::Blue : sf::Color::Red);
    const float innerRadius = CG::SLIME_WIDTH / 2.f - CG::SLIME_BORDER;
    for (int i = 0; i < CG::SLIME_WIDTH; i++)
      for (int j = 0; j < CG::SLIME_HEIGHT; j++)
        if ((i - CG::SLIME_WIDTH / 2) * (i - CG::SLIME_WIDTH / 2) +
                (j - CG::SLIME_HEIGHT) * (j - CG::SLIME_HEIGHT) >=
            (CG::SLIME_WIDTH * CG::SLIME_WIDTH / 4))
          buffer.setPixel(sf::Vector2u(i, j), sf::Color(0, 0, 0, 0));
        else if ((i - CG::SLIME_WIDTH / 2) * (i - CG::SLIME_WIDTH / 2) +
                     (j - CG::SLIME_HEIGHT) * (j - CG::SLIME_HEIGHT) >=
                 innerRadius * innerRadius)
          buffer.setPixel(sf::Vector2u(i, j), sf::Color::Black);
    if (m_alignLeft) {
      // Draw the eyeball (local coordinates of the center: (3*w/4, h/2))
      for (int i = 0; i < CG::SLIME_WIDTH; i++)
        for (int j = 0; j < CG::SLIME_HEIGHT; j++)
          if ((i - 3 * CG::SLIME_WIDTH / 4) * (i - 3 * CG::SLIME_WIDTH / 4) +
                  (j - CG::SLIME_HEIGHT / 2) * (j - CG::SLIME_HEIGHT / 2) <=
              CG::EYE_RADIUS * CG::EYE_RADIUS)
            buffer.setPixel(sf::Vector2u(i, j), sf::Color::White);
    } else
      // Draw the eyeball (local coordinates of the center: (w/4, h/2))
      for (int i = 0; i < CG::SLIME_WIDTH; i++)
        for (int j = 0; j < CG::SLIME_HEIGHT; j++)
          if ((i - CG::SLIME_WIDTH / 4) * (i - CG::SLIME_WIDTH / 4) +
                  (j - CG::SLIME_HEIGHT / 2) * (j - CG::SLIME_HEIGHT / 2) <=
              CG::EYE_RADIUS * CG::EYE_RADIUS)
            buffer.setPixel(sf::Vector2u(i, j), sf::Color::White);

  } else if (name == "background") {
    buffer = sf::Image(sf::Vector2u(CG::WIDTH, CG::HEIGHT), sf::Color::White);
    for (int i = 0; i < CG::WIDTH; ++i)
      for (int j = 0; j < CG::HEIGHT; ++j)
        buffer.setPixel(sf::Vector2u(i, j), sf::Color(0, j * 100 / CG::HEIGHT,
                                                      j * 255 / CG::HEIGHT));
  } else if (name == "ball") {
    buffer = sf::Image(sf::Vector2u(CG::BALL_RADIUS * 2, CG::BALL_RADIUS * 2),
                       sf::Color::Red);
    makeADisk(buffer, 2);
  } else if (name == "dust") {
    // White, to be colored by the particle generator
    buffer = sf::Image(sf::Vector2u(CG::DUST_LENGTH, CG::DUST_LENGTH),
                       sf::Color::White);
  } else if (isPrefix("rc_cloud", name)) {
    ResourceStream stream = fetchStream(name);
    buffer = sf::Image(stream);
  } else if (name == "danger_pt") {
    buffer = sf::Image(sf::Vector2u(CG::DANGERPT_WIDTH, CG::DANGERPT_WIDTH),
                       Colors::DANGER_POINT);
    for (int i = CG::DANGERPT_WIDTH / 10; i < 7 * CG::DANGERPT_WIDTH / 10; ++i)
      for (int j = CG::DANGERPT_WIDTH / 2 - 1; j < CG::DANGERPT_WIDTH / 2 + 2;
           ++j)
        buffer.setPixel(sf::Vector2u(j, i), sf::Color::Black);
    for (int i = CG::DANGERPT_WIDTH / 2 - 2; i < CG::DANGERPT_WIDTH / 2 + 3;
         ++i)
      for (int j = 9 * CG::DANGERPT_WIDTH / 10 - 2;
           j < 9 * CG::DANGERPT_WIDTH / 10 + 2; ++j)
        buffer.setPixel(sf::Vector2u(i, j), sf::Color::Black);
    for (int i = 0; i < CG::DANGERPT_WIDTH; ++i)
      for (int j = 0; j < CG::DANGERPT_WIDTH; ++j) {
        if (-2 * i + CG::DANGERPT_WIDTH > j || 2 * i - CG::DANGERPT_WIDTH > j)
          buffer.setPixel(sf::Vector2u(i, j), sf::Color(0, 0, 0, 0));
      }
  } else if (name == "rEye" || name == "bEye") {
    bool alignLeft = name == "bEye";
    buffer = sf::Image(sf::Vector2u(CG::PUPIL_RADIUS * 2, CG::PUPIL_RADIUS * 2),
                       alignLeft ? sf::Color::Cyan : sf::Color::Magenta);
    makeADisk(buffer, 1);
  } else if (name == "rShockwave" || name == "bShockwave") {
    bool alignLeft = name == "bShockwave";
    buffer = sf::Image(sf::Vector2u(CG::SHOCKWAVE_WIDTH, CG::SHOCKWAVE_HEIGHT),
                       alignLeft ? sf::Color::Cyan : sf::Color::Magenta);
    for (int i = 0; i < CG::SHOCKWAVE_WIDTH; ++i)
      for (int j = 0; j < CG::SHOCKWAVE_HEIGHT; ++j) {
        float normx =
            alignLeft ? (float)i / CG::SHOCKWAVE_WIDTH
                      : (float)(CG::SHOCKWAVE_WIDTH - i) / CG::SHOCKWAVE_WIDTH;
        float normy = (float)(CG::SHOCKWAVE_HEIGHT - j) / CG::SHOCKWAVE_HEIGHT;
        if (normx * normx < normy)
          buffer.setPixel(sf::Vector2u(i, j), sf::Color(0, 0, 0, 0));
      }
  } else if (name == "net") {
    buffer = sf::Image(sf::Vector2u(CG::NET_WIDTH, CG::NET_HEIGHT),
                       sf::Color::Yellow);
  } else if (name == "touch_target_ring") {
    buffer = sf::Image(sf::Vector2u(CG::TOUCH_TARGET_RING_RADIUS * 2,
                                    CG::TOUCH_TARGET_RING_RADIUS * 2),
                       sf::Color::Transparent);
    makeADisk(buffer, CG::TOUCH_TARGET_RING_THICKNESS, Colors::TOUCH_TARGET);
  } else if (name == "touch_target_arrow") {
    // Points to the right
    const int half = CG::TOUCH_TARGET_ARROW_WIDTH / 2;
    const int thickness = 2 * CG::TOUCH_TARGET_RING_THICKNESS;
    buffer = sf::Image(sf::Vector2u(half + thickness, 2 * half),
                       sf::Color::Transparent);
    for (int j = 0; j < 2 * half; ++j)
      for (int i = 0; i < thickness; ++i)
        buffer.setPixel(sf::Vector2u(half - std::abs(j - half) + i, j),
                        Colors::TOUCH_TARGET);
  } else {
    std::ostringstream oss;
    oss << "rc_" << name << "_png";
    ResourceStream rstream = fetchStream(oss.str());
    buffer = sf::Image(rstream);
  }

  return m_cache[name] = std::make_shared<sf::Texture>(buffer);
}

std::shared_ptr<sf::Font> ResourceManager::getFont(const std::string &name) {
  auto iter = m_font_cache.find(name);
  if (iter != m_font_cache.end())
    return iter->second;
  m_stream_cache[name] =
      std::make_shared<ResourceStream>(fetchStream("rc_" + name + "_ttf"));
  return m_font_cache[name] = std::make_shared<sf::Font>(*m_stream_cache[name]);
}

std::map<std::string, std::shared_ptr<sf::Texture>> ResourceManager::m_cache;
std::map<std::string, std::shared_ptr<sf::Font>> ResourceManager::m_font_cache;
std::map<std::string, std::shared_ptr<ResourceStream>>
    ResourceManager::m_stream_cache;

ResourceStream ResourceManager::fetchStream(const std::string &name) {
#include "rc_manager.inc"
  std::ostringstream err_fmt;
  err_fmt << "Resource '" << name << "' not found !";
  throw std::runtime_error(err_fmt.str());
}
