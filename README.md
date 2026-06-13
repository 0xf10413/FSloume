FSloume
=======

Yet another slime volleyball clone.

## Getting started

Ensure you have gcc, boost-python and SFML3 installed.

Then run:
```bash
make launch
```

## Folder hierarchy

```
.
├── android  # Everything related to android builds
├── build  # Temporary build folder
├── config.ini  # Some high-level configuration, made static at build time
├── doc  # Advanced documentation
├── game  # Most of the source code
├── main.cpp  # Entry point
├── Makefile
├── rc  # Resources for the game
├── tests  # Some simple unit-tests
└── tools  # Tools to package the resources statically
```


## BUGS

* ball under the slime
* pause when gameover
* android : exit game then relaunch

## TODO

* Real collision again slime
* Unit test collideWithFixRectangle
* Convert float dt to sf::Time
* Add energy bar for special actions
* Add a max score and finish a round, and reset counters
* Add items
* Add fireflies
* Add different particle generator (gravity, free, …)
* Add skill levels
* Add a tutorial
* Add a story
* Add a multiplayer online mode
