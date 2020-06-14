#include "render_board.h"

RenderBoard::RenderBoard():
  sf::RenderWindow(sf::VideoMode (CG::WIDTH, CG::HEIGHT ), "FSloume")
{
    m_renderTexture.create(getSize().x, getSize().y);
}

Board::GameState RenderBoard::update(const Input &input, float dt)
{
    return m_board.update(input, dt);
}

void RenderBoard::reset()
{
    m_board = Board();
    clear();
    display();
}

void RenderBoard::render()
{
    clear();
    m_board.render(m_renderTexture);
    draw(sf::Sprite(m_renderTexture.getTexture()));
    display();
}
