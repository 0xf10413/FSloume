#include "tools/unique_drawable.h"

/**********************/

UniqueDrawable::UniqueDrawable()
    : m_texture(std::make_shared<sf::Texture>()), m_sprite(*m_texture.get()) {}

void UniqueDrawable::draw(sf::RenderTexture &w) const { w.draw(m_sprite); }

/************************/
HeavyDrawable::HeavyDrawable() : m_image(), m_texture(), m_sprite(m_texture) {}

void HeavyDrawable::draw(sf::RenderTexture &w) const { w.draw(m_sprite); }
