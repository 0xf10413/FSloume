#include "config.h"
#include "sim/world.h"
#include <nanobind/nanobind.h>
#include <nanobind/stl/pair.h>

namespace nb = nanobind;
using namespace nb::literals;

static std::pair<float, float> toPair(sf::Vector2f v) { return {v.x, v.y}; }

NB_MODULE(sloume_sim, m) {
  // Must be called first, otherwise the config constants are not initialized
  Config::init();

  m.doc() = "The rules of FSloume, without any graphics. Positions are in "
            "pixels, speeds in pixels per second, and y points down.";
  m.attr("WIDTH") = CG::WIDTH;
  m.attr("HEIGHT") = CG::HEIGHT;
  m.attr("SLIME_WIDTH") = CG::SLIME_WIDTH;
  m.attr("SLIME_HEIGHT") = CG::SLIME_HEIGHT;
  m.attr("BALL_RADIUS") = CG::BALL_RADIUS;
  m.attr("NET_WIDTH") = CG::NET_WIDTH;
  m.attr("NET_HEIGHT") = CG::NET_HEIGHT;
  m.attr("SHOCKWAVE_WIDTH") = CG::SHOCKWAVE_WIDTH;
  m.attr("SHOCKWAVE_HEIGHT") = CG::SHOCKWAVE_HEIGHT;

  nb::enum_<AI::Difficulty>(m, "Difficulty")
      .value("DISABLED", AI::DISABLED)
      .value("TOO_EASY", AI::TOO_EASY)
      .value("EASY", AI::EASY)
      .value("NORMAL", AI::NORMAL)
      .value("HARD", AI::HARD);

  nb::enum_<World::Serve>(m, "Serve")
      .value("LEFT", World::Serve::LEFT)
      .value("RIGHT", World::Serve::RIGHT);

  nb::enum_<World::State>(m, "State")
      .value("PLAYING", World::State::PLAYING)
      .value("LEFT_LOST", World::State::LEFT_LOST)
      .value("RIGHT_LOST", World::State::RIGHT_LOST);

  nb::class_<Command>(m, "Command")
      .def(
          "__init__",
          [](Command *self, bool left, bool right, bool up, bool down) {
            new (self) Command{left, right, up, down};
          },
          nb::kw_only(), "left"_a = false, "right"_a = false, "up"_a = false,
          "down"_a = false)
      .def_rw("left", &Command::left)
      .def_rw("right", &Command::right)
      .def_rw("up", &Command::up)
      .def_rw("down", &Command::down);

  nb::class_<Slime>(m, "Slime")
      .def_prop_ro("position",
                   [](const Slime &s) { return toPair(s.getPosition()); })
      .def_prop_ro("speed", [](const Slime &s) { return toPair(s.getSpeed()); })
      .def_prop_ro("on_ground", &Slime::getOnGround);

  nb::class_<Ball>(m, "Ball")
      .def_prop_ro("position",
                   [](const Ball &b) { return toPair(b.getPosition()); })
      .def_prop_ro("speed", [](const Ball &b) { return toPair(b.getSpeed()); });

  nb::class_<World>(m, "World",
                    "Plays one point. Its slimes and its ball follow the "
                    "world: read their position to keep it.")
      .def(
          "__init__",
          [](World *self, AI::Difficulty leftAI, AI::Difficulty rightAI,
             World::Serve serve) {
            World::Settings settings;
            settings.leftAI = leftAI;
            settings.rightAI = rightAI;
            new (self) World(settings, serve);
          },
          nb::kw_only(), "left_ai"_a = AI::DISABLED,
          "right_ai"_a = AI::DISABLED, "serve"_a = World::Serve::LEFT)
      .def("update", &World::update, "left"_a, "right"_a, "dt"_a,
           "Advances the world by one step of dt seconds. The command of an "
           "AI slime is ignored.")
      .def_prop_ro("left_slime", &World::getLeftSlime)
      .def_prop_ro("right_slime", &World::getRightSlime)
      .def_prop_ro("ball", &World::getBall)
      .def_prop_ro(
          "left_shockwave",
          [](const World &w) {
            return toPair(w.getLeftShockwave().getPosition());
          },
          "Its position, on the far wall or beyond if there is none.")
      .def_prop_ro(
          "right_shockwave",
          [](const World &w) {
            return toPair(w.getRightShockwave().getPosition());
          },
          "Its position, on the far wall or beyond if there is none.");
}
