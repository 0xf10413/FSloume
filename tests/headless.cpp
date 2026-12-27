/* Entities own sprites and textures, and creating a texture requires a display.
 * These definitions take precedence over the ones from the shared libraries, so
 * that the physics can be tested without any display.
 * TODO: remove once the physics do not depend on the rendering anymore. */
#include "rc_manager.h"
#include <SFML/Window/GlResource.hpp>

sf::GlResource::GlResource() {}

std::shared_ptr<sf::Texture> ResourceManager::getTexture(const std::string &) {
  return std::make_shared<sf::Texture>();
}
