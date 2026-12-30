#pragma once

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/InputStream.hpp>
#include <functional>
#include <map>
#include <string>
#include <string_view>
#include <vector>

class ResourceStream : public sf::InputStream {
private:
  std::vector<const char *> m_resource; // Array of arrays
  std::vector<size_t> m_resource_sizes; // Array of array sizes
  std::optional<std::size_t>
      m_cur_byte; // Index of the next unread byte in the whole resource
  std::optional<std::size_t> m_total_size; // Total size of the resource

public:
  ResourceStream(const char *resource[], size_t resourceSizes);
  ResourceStream(const ResourceStream &) = delete;
  ResourceStream &operator=(const ResourceStream &) = delete;
  ResourceStream(ResourceStream &&) = default;
  virtual ~ResourceStream() = default;

  virtual std::optional<std::size_t> read(void *data,
                                          std::size_t size) override;
  virtual std::optional<std::size_t> seek(std::size_t position) override;
  virtual std::optional<std::size_t> tell() override;
  virtual std::optional<std::size_t> getSize() override;
};

/// Owns the textures and the fonts. They are never freed: the references stay
/// valid until the end of the program.
class ResourceManager {
private:
  static std::map<std::string, sf::Texture, std::less<>> m_cache;
  static std::map<std::string, sf::Font, std::less<>> m_font_cache;
  static std::map<std::string, ResourceStream> m_stream_cache;
  static ResourceStream fetchStream(std::string_view name);

public:
  static const sf::Texture &getTexture(std::string_view name);
  static const sf::Font &getFont(std::string_view name);
};
