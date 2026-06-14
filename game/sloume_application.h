#pragma once

#include <SFML/Graphics/RenderWindow.hpp>

#include "board.h"

/// Refactored SloumeGame class.
///
/// Contains the main logic to set up the rendering context, as well as the main window.
class SloumeApplication : public sf::RenderWindow
{
private:
    Board m_board;

    // TODO: missing background
public:
    SloumeApplication();
    int mainLoop();
};
