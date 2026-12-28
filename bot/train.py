"""Trains a bot against an AI, then measures how often it wins."""

import argparse
from pathlib import Path

import sloume_sim as sim
import torch
from stable_baselines3 import PPO
from stable_baselines3.common.env_util import make_vec_env

from env import SloumeEnv

OPPONENTS = {
    "too_easy": sim.Difficulty.TOO_EASY,
    "easy": sim.Difficulty.EASY,
    "normal": sim.Difficulty.NORMAL,
    "hard": sim.Difficulty.HARD,
}


def evaluate(model: PPO, opponent: sim.Difficulty, nb_points: int) -> tuple[int, int]:
    """Returns the numbers of points won and lost. The others never ended."""
    env = SloumeEnv(opponent)
    won = lost = 0
    for i in range(nb_points):
        observation, _ = env.reset(seed=i)
        done = False
        while not done:
            action, _ = model.predict(observation, deterministic=True)
            observation, reward, terminated, truncated, _ = env.step(action)
            won += reward > 0
            lost += reward < 0
            done = terminated or truncated
    return won, lost


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("file", type=Path, help="where to save the bot (.zip)")
    parser.add_argument("--opponent", choices=OPPONENTS, default="easy")
    parser.add_argument("--actions", type=int, default=3_500_000)
    parser.add_argument("--resume", type=Path, help="bot to start from")
    parser.add_argument("--points", type=int, default=100, help="to measure it")
    args = parser.parse_args()
    if args.actions == 0 and not args.resume:
        parser.error("--actions 0 needs --resume, to choose the bot to measure")

    torch.set_num_threads(1)  # faster than several, for such a small network
    env = make_vec_env(lambda: SloumeEnv(OPPONENTS[args.opponent]), n_envs=8)
    if args.resume:
        model = PPO.load(args.resume, env, device="cpu")
    else:
        model = PPO(
            "MlpPolicy",
            env,
            n_steps=1024,
            batch_size=256,
            gamma=0.995,
            ent_coef=0.005,
            device="cpu",
            verbose=1,
        )
    if args.actions > 0:
        try:
            model.learn(args.actions)
        except KeyboardInterrupt:
            print("Interrupted, saving the bot")
        model.save(args.file)

    for name, opponent in OPPONENTS.items():
        won, lost = evaluate(model, opponent, args.points)
        print(f"{name}: {won} won, {lost} lost, {args.points - won - lost} unfinished")


if __name__ == "__main__":
    main()
