import sloume_sim as sim

STEP = 1 / 60


def test_doing_nothing_loses() -> None:
    # If the left slime served, the ball would stay on top of it forever
    world = sim.World(right_ai=sim.Difficulty.EASY, serve=sim.Serve.RIGHT)
    state = sim.State.PLAYING
    for _ in range(600):
        state = world.update(sim.Command(), sim.Command(), STEP)
        if state != sim.State.PLAYING:
            break
    assert state == sim.State.LEFT_LOST


def test_commands_move_the_slime() -> None:
    world = sim.World()
    x, y = world.left_slime.position
    for _ in range(10):
        world.update(sim.Command(right=True, up=True), sim.Command(), STEP)
    slime = world.left_slime
    assert slime.position[0] > x and slime.position[1] < y
    assert not slime.on_ground
