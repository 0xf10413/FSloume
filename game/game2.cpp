#include "game2.h"
#include "config.h"
#include "tools/input.h"

#include <SFML/Window/Event.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/RenderTexture.hpp>

Game2::Game2() : sf::RenderWindow(sf::VideoMode(sf::Vector2u(CG::WIDTH, CG::HEIGHT)), "FSloume")
{
    setFramerateLimit(60);
}

int Game2::mainLoop()
{
    sf::Clock clock;
    sf::RenderTexture renderTexture(getSize());

    Input input;

    while (isOpen())
    {
        while(const std::optional event = pollEvent())
        {
            input.process(*event);

            if (event->is<sf::Event::Closed>())
                close();
            if (const auto *keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (keyPressed->code == sf::Keyboard::Key::Escape)
                    close();
            }
        }

        clear();
        float dt = clock.restart().asSeconds();
        m_board.update(input, dt);
        m_board.render(renderTexture);
        draw(sf::Sprite(renderTexture.getTexture()));
        display();
    }
    return 0;
}
