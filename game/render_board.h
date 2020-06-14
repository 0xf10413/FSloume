#pragma once

#include "board.h"

class RenderBoard : public sf::RenderWindow
{
private:
    Board m_board;
    sf::RenderTexture m_renderTexture;
public:
    RenderBoard();
    void reset();
    void render();
    Board::GameState update(const Input &input, float dt);

};
