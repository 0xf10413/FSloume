#include <boost/python.hpp>
#include "config.h"
#include "board.h"
#include "render_board.h"
#include "tools/utils.h"
#include <iostream>

BOOST_PYTHON_MODULE(libsloume_game)
{
    using namespace boost::python;
    Config();
    enum_<Board::GameVictoryState>("GameVictoryState")
        .value("Playing", Board::GameVictoryState::PLAYING)
        .value("Player1Lost", Board::GameVictoryState::PLAYER1_LOST)
        .value("Player2Lost", Board::GameVictoryState::PLAYER2_LOST);
    
    class_<Board::GameState>("GameState")
        .def_readonly("leftSlimePosition", &Board::GameState::leftSlimePosition)
        .def_readonly("leftSlimeSpeed", &Board::GameState::leftSlimeSpeed)
        .def_readonly("rightSlimePosition", &Board::GameState::rightSlimePosition)
        .def_readonly("rightSlimeSpeed", &Board::GameState::rightSlimeSpeed)
        .def_readonly("ballPosition", &Board::GameState::ballPosition)
        .def_readonly("ballSpeed", &Board::GameState::ballSpeed)
        .def_readonly("victoryState", &Board::GameState::victoryState)
        ;
    class_<sf::Vector2f>("Vec2f")
        .def_readonly("x", &sf::Vector2f::x)
        .def_readonly("y", &sf::Vector2f::y)
        //.def(str(self))
        ;

    void (Input::*process)(const std::string &) = &Input::process;
    class_<Input>("Input")
        .def("process", process);
    class_<Board>("Board")
        .def("update", &Board::update);

    class_<RenderBoard, boost::noncopyable>("RenderBoard")
        .def("update", &RenderBoard::update)
        .def("reset", &RenderBoard::reset)
        .def("render", &RenderBoard::render);
}
