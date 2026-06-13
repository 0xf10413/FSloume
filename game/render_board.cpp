#include "render_board.h"

RenderBoard::RenderBoard()
    : sf::RenderWindow(sf::VideoMode({static_cast<unsigned int>(CG::WIDTH),
                                      static_cast<unsigned int>(CG::HEIGHT)}),
                       "FSloume") {
  assert(m_renderTexture.resize({getSize().x, getSize().y}));
}

Board::GameState RenderBoard::update(const Input &input, float dt) {
  return m_board.update(input, dt);
}

void RenderBoard::reset() {
  m_board = Board();
  clear();
  display();
}

void RenderBoard::render() {
  clear();
  m_board.render(m_renderTexture);
  draw(sf::Sprite(m_renderTexture.getTexture()));
  display();
}
