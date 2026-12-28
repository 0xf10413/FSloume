"""The game, as an environment for reinforcement learning."""

from collections.abc import Callable
from typing import Any

import gymnasium as gym
import numpy as np
import sloume_sim as sim

STEP = 1 / 60
STEPS_PER_ACTION = 4  # 15 actions per second
MAX_ACTIONS = 60 * 15  # a point may never end: give up after a minute
MAX_OPENING_ACTIONS = 8


class SloumeEnv(gym.Env[np.ndarray, np.ndarray]):
    """Plays one point per episode, as the left slime, against an AI.

    An action is a pair: none/left/right, and none/up/down.
    """

    action_space = gym.spaces.MultiDiscrete([3, 3])
    observation_space = gym.spaces.Box(-np.inf, np.inf, (16,), np.float32)

    def __init__(
        self,
        opponent: sim.Difficulty,
        on_step: Callable[[sim.World], None] | None = None,
    ) -> None:
        """on_step is called after each step of the simulation."""
        self.opponent = opponent
        self.on_step = on_step

    def reset(
        self, *, seed: int | None = None, options: dict[str, Any] | None = None
    ) -> tuple[np.ndarray, dict[str, Any]]:
        super().reset(seed=seed)
        self.nb_actions = 0
        serve = sim.Serve.LEFT if self.np_random.random() < 0.5 else sim.Serve.RIGHT
        self.world = sim.World(right_ai=self.opponent, serve=serve)

        # The simulation has no randomness: without random first moves, the bot
        # would learn a single point by heart
        for _ in range(self.np_random.integers(MAX_OPENING_ACTIONS + 1)):
            self._play(self.np_random.integers(3, size=2))
        return self._observe(), {}

    def step(
        self, action: np.ndarray
    ) -> tuple[np.ndarray, float, bool, bool, dict[str, Any]]:
        state = self._play(action)
        self.nb_actions += 1
        reward = {
            sim.State.PLAYING: 0.0,
            sim.State.LEFT_LOST: -1.0,
            sim.State.RIGHT_LOST: 1.0,
        }[state]
        terminated = state != sim.State.PLAYING
        truncated = not terminated and self.nb_actions >= MAX_ACTIONS
        return self._observe(), reward, terminated, truncated, {}

    def _play(self, action: np.ndarray) -> sim.State:
        horizontal, vertical = action
        command = sim.Command(
            left=bool(horizontal == 1),
            right=bool(horizontal == 2),
            up=bool(vertical == 1),
            down=bool(vertical == 2),
        )
        state = sim.State.PLAYING
        for _ in range(STEPS_PER_ACTION):
            state = self.world.update(command, sim.Command(), STEP)
            if self.on_step:
                self.on_step(self.world)
            if state != sim.State.PLAYING:
                break
        return state

    def _observe(self) -> np.ndarray:
        """Distances are scaled by the size of the court."""
        world = self.world
        values: list[float] = []
        for body in (world.left_slime, world.right_slime, world.ball):
            (x, y), (vx, vy) = body.position, body.speed
            values += [
                2 * x / sim.WIDTH - 1,
                2 * y / sim.HEIGHT - 1,
                vx / sim.WIDTH,
                vy / sim.HEIGHT,
            ]
        values += [world.left_slime.on_ground, world.right_slime.on_ground]
        for x, _ in (world.left_shockwave, world.right_shockwave):
            values.append(np.clip(2 * x / sim.WIDTH - 1, -2, 2))
        return np.array(values, dtype=np.float32)
