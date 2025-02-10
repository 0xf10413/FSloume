#!/usr/bin/env python3
# Copyright flo <flo@knightknight>
# Distributed under terms of the MIT license.
import libsloume_game as sloume
import itertools as it
import random
import math
import time
from collections import namedtuple

import torch
import torch.nn as nn
import torch.nn.functional as F
import torch.optim as optim

import matplotlib
import matplotlib.pyplot as plt

VERTICAL_ACTIONS = ("UP", "")
HORIZONTAL_ACTIONS = ("LEFT", "RIGHT", "")
ACTIONS = list(",".join(i) for i in it.product(VERTICAL_ACTIONS, HORIZONTAL_ACTIONS))
print(f"{ACTIONS=}")

is_ipython = 'inline' in matplotlib.get_backend()
if is_ipython:
    from IPython import display

plt.ion()


Transition = namedtuple('Transition', ('state', 'action', 'next_state', 'reward'))

class ReplayMemory(object):

    def __init__(self, capacity):
        self.capacity = capacity
        self.memory = []
        self.position = 0

    def push(self, *args):
        """Saves a transition."""
        if len(self.memory) < self.capacity:
            self.memory.append(None)
        self.memory[self.position] = Transition(*args)
        self.position = (self.position + 1) % self.capacity

    def sample(self, batch_size):
        return random.sample(self.memory, batch_size)

    def __len__(self):
        return len(self.memory)


class DQN(nn.Module):
    def __init__(self, nb_params):
        super().__init__()
        self.l1 = nn.Linear(nb_params, 30)
        self.l2 = nn.Linear(30, 40)
        self.l3 = nn.Linear(40, len(ACTIONS))
    
    def forward(self, x):
        x = F.relu(self.l1(x))
        x = F.relu(self.l2(x))
        x = F.relu(self.l3(x))
        return x

# Hyper params
BATCH_SIZE = 128
GAMMA = 0.999
EPS_START = 0.9
EPS_END = 0.05
EPS_DECAY = 200
TARGET_UPDATE = 10

policy_net = DQN(8)
target_net = DQN(8)
target_net.load_state_dict(policy_net.state_dict())
target_net.eval()

optimizer = optim.RMSprop(policy_net.parameters())
memory = ReplayMemory(10000)
steps_done = 0

def select_action(state):
    global steps_done
    sample = random.random()
    eps_thresh = EPS_END + (EPS_START - EPS_END) * math.exp(-steps_done / EPS_DECAY)
    steps_done += 1
    if sample > eps_thresh:
        with torch.no_grad():
            return policy_net(state).max(1)[1].view(1,1)
    else:
        return torch.tensor([[random.randrange(len(ACTIONS))]], dtype=torch.long)

episode_durations = []


def plot_durations():
    plt.figure(2)
    plt.clf()
    durations_t = torch.tensor(episode_durations, dtype=torch.float)
    plt.title('Training...')
    plt.xlabel('Episode')
    plt.ylabel('Duration')
    plt.plot(durations_t.numpy())
    # Take 100 episode averages and plot them too
    if len(durations_t) >= 100:
        means = durations_t.unfold(0, 100, 1).mean(1).view(-1)
        means = torch.cat((torch.zeros(99), means))
        plt.plot(means.numpy())

    plt.pause(0.001)  # pause a bit so that plots are updated
    if is_ipython:
        display.clear_output(wait=True)
        display.display(plt.gcf())


def optimize_model():
    if len(memory) < BATCH_SIZE:
        return
    transitions = memory.sample(BATCH_SIZE)
    # Transpose the batch (see https://stackoverflow.com/a/19343/3343043 for
    # detailed explanation). This converts batch-array of Transitions
    # to Transition of batch-arrays.
    batch = Transition(*zip(*transitions))

    # Compute a mask of non-final states and concatenate the batch elements
    # (a final state would've been the one after which simulation ended)
    non_final_mask = torch.tensor(tuple(map(lambda s: s is not None,
                                          batch.next_state)), dtype=torch.bool)
    non_final_next_states = torch.cat([s for s in batch.next_state
                                                if s is not None])

    state_batch = torch.cat(batch.state)
    action_batch = torch.cat(batch.action)
    reward_batch = torch.cat(batch.reward)

    # Compute Q(s_t, a) - the model computes Q(s_t), then we select the
    # columns of actions taken. These are the actions which would've been taken
    # for each batch state according to policy_net
    state_action_values = policy_net(state_batch).gather(1, action_batch)

    # Compute V(s_{t+1}) for all next states.
    # Expected values of actions for non_final_next_states are computed based
    # on the "older" target_net; selecting their best reward with max(1)[0].
    # This is merged based on the mask, such that we'll have either the expected
    # state value or 0 in case the state was final.
    next_state_values = torch.zeros(BATCH_SIZE)
    next_state_values[non_final_mask] = target_net(non_final_next_states).max(1)[0].detach()
    # Compute the expected Q values
    expected_state_action_values = (next_state_values * GAMMA) + reward_batch

    # Compute Huber loss
    loss = F.smooth_l1_loss(state_action_values, expected_state_action_values.unsqueeze(1))

    # Optimize the model
    optimizer.zero_grad()
    loss.backward()
    for param in policy_net.parameters():
        param.grad.data.clamp_(-1, 1)
    optimizer.step()

def state_to_tensor(state):
    """Casts a state to a tensor"""
    return torch.tensor([[
        (state.leftSlimePosition.x-225)/900, (state.leftSlimePosition.y-480)/480,
        state.leftSlimeSpeed.x/(900/5), state.leftSlimeSpeed.y/40,
        (state.ballPosition.x - 900/2)/900, (state.ballPosition.y - 480/2)/480,
        state.ballSpeed.x/60, state.ballSpeed.y/60,
        #state.rightSlimePosition.x, state.rightSlimePosition.y,
        #state.rightSlimeSpeed.x, state.rightSlimeSpeed.y,
        #state.victoryState,
    ]])


num_episodes = 5000
fps = 1/20
board = sloume.RenderBoard()
for i_episode in range(num_episodes):
    input = sloume.Input()
    board.reset()
    state = state_to_tensor(board.update(input, fps))
    for t in range(20000):
        # Select and perform an action
        action = select_action(state)
        print(f"{ACTIONS[action]=}")
        # TODO: tensorize...
        input.process(ACTIONS[action])
        state = board.update(input, fps)
        board.render()
        #time.sleep(fps)
        done = state.victoryState != sloume.GameVictoryState.Playing
        reward = 1
        if state.victoryState == sloume.GameVictoryState.Player1Lost:
            reward = -100
        elif state.victoryState == sloume.GameVictoryState.Player2Lost:
            reward = +100 # Can't reward too much as it cannot figure out why it won
        reward = torch.tensor([reward])
        state = state_to_tensor(state)
        print(f"{state=}")

        # Observe new state
        if not done:
            next_state = state
        else:
            next_state = None

        # Store the transition in memory
        memory.push(state, action, next_state, reward)

        # Move to the next state
        state = next_state

        # Perform one step of the optimization
        optimize_model()
        if done:
            print("GAME IS DONE")
            episode_durations.append(t+1)
            plot_durations()
            break

    # Update the target network, copying all weights and biases in DQN
    if i_episode % TARGET_UPDATE == 0:
        target_net.load_state_dict(policy_net.state_dict())

print("complete")


"""

    print("="*20)
    action = random.choice(ACTIONS)
    print(f"{action=}")
    input.process(action)
    state = board.update(input, 0.1)
    print(f"{state.leftSlimePosition.x=} {state.leftSlimePosition.y=}")
    print(f"{state.leftSlimeSpeed.x=} {state.leftSlimeSpeed.y=}")
    print(f"{state.rightSlimePosition.x=} {state.rightSlimePosition.y=}")
    print(f"{state.rightSlimeSpeed.x=} {state.rightSlimeSpeed.y=}")
    print(f"{state.victoryState=}")
"""
