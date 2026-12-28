"""Shows a bot playing against an AI, point after point, in a window.

As in training, the first moves of each point (up to half a second) are random.
"""

import argparse
from pathlib import Path

import pygame
import sloume_sim as sim
from stable_baselines3 import PPO

from env import STEP, SloumeEnv
from train import OPPONENTS

PAUSE = 1  # seconds between two points


class Window:
    def __init__(self, opponent: str) -> None:
        pygame.init()
        pygame.display.set_caption("FSloume bot")
        self.screen = pygame.display.set_mode(
            (sim.WIDTH, sim.HEIGHT), pygame.SCALED | pygame.RESIZABLE
        )
        self.font = pygame.font.Font(None, 40)
        self.clock = pygame.time.Clock()
        self.opponent = opponent.replace("_", " ")
        self.bot_score = self.ai_score = 0

    def show(self, world: sim.World) -> None:
        """Draws the world, then waits to follow the speed of the game."""
        for event in pygame.event.get():
            if event.type == pygame.QUIT or (
                event.type == pygame.KEYDOWN and event.key == pygame.K_ESCAPE
            ):
                raise SystemExit

        self.screen.fill("midnightblue")
        net = pygame.Rect(0, 0, sim.NET_WIDTH, sim.NET_HEIGHT)
        net.midbottom = (sim.WIDTH // 2, sim.HEIGHT)
        pygame.draw.rect(self.screen, "yellow", net)

        self._draw_slime(world.left_slime, "blue")
        self._draw_slime(world.right_slime, "red")
        self._draw_shockwave(world.left_shockwave, "cyan", 1)
        self._draw_shockwave(world.right_shockwave, "magenta", -1)
        pygame.draw.aacircle(self.screen, "red", world.ball.position, sim.BALL_RADIUS)

        text = f"bot {self.bot_score} - {self.ai_score} {self.opponent} AI"
        image = self.font.render(text, True, "white")
        self.screen.blit(image, image.get_rect(midtop=(sim.WIDTH // 2, 10)))

        pygame.display.flip()
        self.clock.tick(1 / STEP)

    def _draw_slime(self, slime: sim.Slime, color: str) -> None:
        pygame.draw.aacircle(
            self.screen,
            color,
            slime.position,
            sim.SLIME_WIDTH // 2,
            draw_top_left=True,
            draw_top_right=True,
        )

    def _draw_shockwave(
        self, position: tuple[float, float], color: str, direction: int
    ) -> None:
        """direction is 1 toward the right, -1 toward the left."""
        x, y = position
        if not 0 < x < sim.WIDTH:
            return
        back = x - direction * sim.SHOCKWAVE_WIDTH / 2
        front = x + direction * sim.SHOCKWAVE_WIDTH / 2
        top = y - sim.SHOCKWAVE_HEIGHT
        pygame.draw.polygon(self.screen, color, [(back, y), (front, top), (front, y)])


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("file", type=Path, help="the bot (.zip)")
    parser.add_argument("--opponent", choices=OPPONENTS, default="easy")
    args = parser.parse_args()

    model = PPO.load(args.file, device="cpu")
    window = Window(args.opponent)
    env = SloumeEnv(OPPONENTS[args.opponent], on_step=window.show)
    while True:
        observation, _ = env.reset()
        done = False
        while not done:
            action, _ = model.predict(observation, deterministic=True)
            observation, reward, terminated, truncated, _ = env.step(action)
            done = terminated or truncated
        window.bot_score += reward > 0
        window.ai_score += reward < 0
        for _ in range(round(PAUSE / STEP)):
            window.show(env.world)


if __name__ == "__main__":
    main()
