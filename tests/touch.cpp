#include "config.h"
#include "tools/controls.h"
#include <catch2/catch_test_macros.hpp>

namespace {
// Position of the slime: in the air, on the left side.
// The positions are functions, as the config is only known after Config::init()
sf::Vector2f slime() { return sf::Vector2f(CG::WIDTH / 4, 3 * CG::HEIGHT / 4); }

// Places to touch, one for each command: jump, move left, move right, go down
sf::Vector2i top() { return {CG::WIDTH / 8, CG::HEIGHT / 4}; }
sf::Vector2i bottomLeft() { return {CG::WIDTH / 20, CG::HEIGHT - 10}; }
sf::Vector2i bottomRight() { return {CG::WIDTH - 10, CG::HEIGHT - 10}; }
sf::Vector2i underSlime() { return {CG::WIDTH / 4 + 10, CG::HEIGHT - 10}; }

// Helpers: put fingers on the screen, numbered from 0, to read their commands,
// and compare two commands
FingerCommands read(std::initializer_list<sf::Vector2i> fingers) {
  Input input;
  unsigned int i = 0;
  for (const sf::Vector2i &finger : fingers)
    input.process(sf::Event::TouchBegan{i++, finger});
  return readFingerCommands(input, slime());
}

bool same(const Command &a, const Command &b) {
  return a.left == b.left && a.right == b.right && a.up == b.up &&
         a.down == b.down;
}
} // namespace

TEST_CASE("Each finger gives its command", "[touch]") {
  Config::init();
  CHECK(same(read({})[0], {}));
  CHECK(same(read({bottomLeft()})[0], {.left = true}));
  CHECK(same(read({bottomRight()})[0], {.right = true}));
  CHECK(same(read({top()})[0], {.up = true}));
  CHECK(same(read({underSlime()})[0], {.down = true}));

  const FingerCommands commands = read({bottomRight(), top()});
  CHECK(same(commands[0], {.right = true}));
  CHECK(same(commands[1], {.up = true}));
}

TEST_CASE("The finger with the highest number moves the slime", "[touch]") {
  Config::init();
  const FingerCommands commands = read({bottomLeft(), bottomRight()});
  CHECK(same(commands[0], {}));
  CHECK(same(commands[1], {.right = true}));
}

TEST_CASE("Going down ignores the other fingers", "[touch]") {
  Config::init();
  const FingerCommands commands = read({bottomRight(), underSlime()});
  CHECK(same(commands[0], {}));
  CHECK(same(commands[1], {.down = true}));
}

TEST_CASE("Jumping has priority over going down", "[touch]") {
  Config::init();
  const FingerCommands commands = read({underSlime(), top()});
  CHECK(same(commands[0], {.left = true}));
  CHECK(same(commands[1], {.up = true}));
}

TEST_CASE("A finger that leaves the screen gives no command", "[touch]") {
  Config::init();
  Input input;
  input.process(sf::Event::TouchBegan{0, bottomLeft()});
  input.process(sf::Event::TouchBegan{1, top()});
  input.process(sf::Event::TouchEnded{0, bottomLeft()});
  const FingerCommands commands = readFingerCommands(input, slime());
  CHECK(same(commands[0], {}));
  CHECK(same(commands[1], {.up = true}));
}

TEST_CASE("A player can use the keyboard and the fingers together", "[touch]") {
  Config::init();
  Input input;
  input.process(sf::Event::KeyPressed{.code = sf::Keyboard::Key::A});
  input.process(sf::Event::TouchBegan{0, top()});
  CHECK(same(readCommand(input, true, slime()), {.left = true, .up = true}));
  CHECK(same(readCommand(input, false, slime()), {})); // Only the left player
}

TEST_CASE("Fingers over the maximum are ignored", "[touch]") {
  Config::init();
  Input input;
  const unsigned int tooMany = CG::NB_MAX_FINGERS;
  input.process(sf::Event::TouchBegan{0, top()});
  input.process(sf::Event::TouchBegan{tooMany, bottomLeft()});
  input.process(sf::Event::TouchMoved{tooMany, bottomRight()});
  CHECK(same(readCommand(input, true, slime()), {.up = true}));
  input.process(sf::Event::TouchEnded{tooMany, bottomRight()});
  CHECK(same(readCommand(input, true, slime()), {.up = true}));
}
