# FSloume

## The court

The _court_ is the area where the game is played. It is bounded by the _ground_, the _ceiling_ and two _walls_.

The _net_ stands on the ground, in the middle of the court. It separates the court into two _sides_: _left_ and _right_.

A _slime_ is a half-disc, flat side down. There is one on each side: the _left slime_ (blue) and the _right slime_ (red). A slime can never leave its side. The other slime is its _opponent_.

The _position_ of a slime is the middle of its flat side. The position of the ball is its centre.

The _ball_ bounces on the slimes, the net, the walls and the ceiling. It can go over the net.

## Axes and units

The _origin_ is the top left corner of the court.

The _x axis_ is horizontal and points to the _right_: the left wall is at `x = 0`, and the right wall at `x = width`.

The _y axis_ is vertical and points _down_: the ceiling is at `y = 0`, and the ground at `y = height`.

```
(0, 0) ─────────────► x
  │
  │       court
  │
  ▼
  y            (width, height)
```

As a consequence, _higher_ always means a smaller `y`, and something that goes up has a negative vertical speed.

_Gravity_ is the constant downward acceleration of the ball, and of the slimes when they are in the air. It is therefore positive. Shockwaves are not subject to it.

Distances are in pixels and durations in seconds.

## Who plays

Each slime is controlled either by a _player_, who is always human, or by an _AI_.

A _bot_ is a program outside of the game that plays through the Python module of the simulation. It sends commands, as a player does. It is not an AI: AIs are part of the simulation.

A _command_ is what a player or a bot asks their slime to do at a given moment: any combination of _left_, _right_, _up_ and _down_. Opposite directions cancel each other.

The _difficulty_ of an AI tells which moves it knows. Each level adds to the previous one:
* _too easy_: moves left and right
* _easy_: jumps, to reach the ball or to dodge a shockwave
* _normal_: double jumps, dashes and lands fast
* _hard_: attacks with ground pounds.

## Points and score

A _point_ is the unit of play. It starts with a serve and ends as soon as the ball touches the ground. The slime on that side _loses_ the point, and its opponent _wins_ it.

The _serve_ is the start of a point: the ball drops from above one of the slimes, which is said to be _serving_. The left slime serves first. Then, the winner of a point serves the next one.

The _score_ of a slime is the number of points it has won.

A _game_ is a series of points during which the scores are kept. It has no winner and no end: it lasts until the player restarts it or goes back to the title screen.

A point is _endless_ if the ball may touch the ground without ending it. Nobody wins or loses an endless point.

## Game modes

The _mode_ tells who controls the slimes:

| Mode | Left slime | Right slime | Notes |
|---|---|---|---|
| _Title_ | normal AI | hard AI | Played behind the main menu. The score is not kept. |
| _One player_ | player | easy AI | |
| _Two players_ | player | player | Not available on Android. |
| _Demo_ | normal AI | hard AI | The same AIs as on the title screen, without the main menu. The score is kept. |
| _Test_ | player | player | The point is endless. On Android, nobody controls the right slime. |

The _main menu_ is shown on the title screen, to choose a mode. The _pause menu_ is shown when a game is _paused_, to resume it, restart it or go back to the title screen.

## Moves

A slime _moves_ left or right at a constant speed, on the ground or in the air.

A _dash_ is a move at twice the normal speed. It starts on the ground. A player triggers it by releasing a direction and quickly asking for it again, and it lasts until the direction is released. An AI can dash at will, but only on the ground.

A _jump_ starts from the ground, by going up.

A _double jump_ is a second impulse given in the air, by going up again or by still holding up. It is only possible after a short delay, and once per jump.

A _dive_ is a sudden fall to the ground, much faster than with gravity alone. It is not a move by itself, but a part of the two moves below.

A _fast landing_ cuts a jump or a double jump short, by going down: the slime dives.

A _ground pound_ is the only attack. It is triggered by going up during a fast landing, provided that the slime is higher than the top of the net. In practice, this requires a double jump. The slime hops, spins, then dives, faster than in a fast landing. A shockwave starts when it lands.

## Shockwaves

A _shockwave_ runs along the ground, from the slime that _sent_ it toward its opponent, faster and faster. The net does not stop it. It is the highest at the _front_, and gets lower towards the _back_.

A shockwave is named after the slime that sent it: the _left shockwave_ is sent by the left slime, and threatens the right one. Each slime has at most one shockwave at a time: a new one replaces the previous one.

If a shockwave touches the opponent, the opponent is _pushed back_: it is thrown away from the net, and ignores all commands until it lands. A slime can _dodge_ a shockwave by jumping over it.

If a shockwave touches the ball, the ball is sent high up in the air.

## Ball and prediction

A _hit_ is a bounce of the ball on a slime. Bounces on anything else are not hits.

The _predicted path_ is where the ball is about to go, assuming that the slimes of the players keep their current horizontal speed, that those of the AIs do not move left or right, and that no shockwave touches anything. The prediction only covers a short time.

The _danger point_ is the place where the predicted path touches the ground. There is none if the ball is not about to land, or if the point is endless.

## Simulation and rendering

The _simulation_ is everything that decides what happens during a point: rules, physics and AIs. It knows nothing about graphics.

The _world_ is the state of the simulation for a single point: slimes, ball, net, shockwaves and danger point. Each point is played in a new world. The world knows neither the score nor the mode.

A _step_ advances the world by a short duration. Steps computed only for the prediction are _predicted steps_: they have no effect on the actual world.

_Rendering_ is drawing the world, the scenery, the scores and the menus on the screen. It never changes the world.

The _scenery_ has no effect on the simulation. It is made of:
* the _background_
* the _clouds_, which may bring _precipitation_: _rain_ or _snow_
* the _particles_: short-lived sprites, such as the stars that burst out of a hit, or the _dust_ raised by a slime that lands from a ground pound.

An _effect_ is what the rendering adds to a slime or to the ball to show how it moves. Collisions still use the regular shapes.
* _Wind lines_: white streaks behind a slime that dashes or dives.
* _Air ring_: a white ring that spreads where a slime pushes off for a double jump.
* _Stretched_: longer in the direction of the movement, and thinner across it. It shows speed, or the start of a double jump.
* _Squashed_: flattened against what was just hit, and wider across. It shows an impact: the landing of a dive, or a bounce of the ball.

A _touch target_ shows where a finger touches the screen. It is made of:
* a _touch target ring_ around the finger
* a _touch target arrow_ above the ring, which tells the command given by the finger. There is none in the menus, or if the finger is ignored.
