FSloume
=======

Yet another slime volleyball clone.

## Getting started

Ensure you have gcc, boost-python and SFML3 installed.

Then run:
```bash
cmake -B build
cmake --build build -j 8
./build/fsloume
```

Tests are also built at the same time, you can run them via:
```
./build/test
```

## Formatting code

Keep the code formatted! Here's how to trigger it manually.

```bash
for file in game/{**/*,*}{.cpp,.h} tests/{**/*,*}.cpp; do
  clang-format -i $file
done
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

## Android

Open the `android` folder in android-studio. Fix the few errors you encounter (should be linked to bad versions).

Once configured, and once gradle can be used in a standalone fashion, you can use the Makefile to build and install the apk.

### Common issues

Bad gradle version: android-studio will suggest a fix.

Missing SDK version: android-studio will suggest filling `android/local.properties`. Add `sdk.dir=/home/USER/Android/Sdk` (or whatever the path towards the SDK) within.

## BUGS

* unexpected shockwave when using `Q` key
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
