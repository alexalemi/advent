# %% [markdown]
# # Advent of code : Day 2
# Looks like today we have to count states as we go through a repeating cycle.


with open("../input/02.txt") as f:
    data_string = f.read().strip()

data_string

tests = [("obbvb", 16),
         ("roygbv", 11),
         ("vbgyor", 30),
         ("vvvvvv", 35)]


def new_state(state):
    """Given a current color, gives us the next color."""
    match state:
        case "r": 
            return "o"
        case "o":
            return "y"
        case "y":
            return "g"
        case "g":
            return "b"
        case "b":
            return "v"
        case "v":
            return "r"


# %%

def step(waypoint, state):
    """Return the count where count is the number of steps you have to walk to get to the waypoint."""
    count = 1
    state = new_state(state)
    while waypoint != state:
        count += 1
        state = new_state(state)
    return count


def follow(steps):
    state = "r"
    total = 0
    for x in steps:
        total += step(x, state)
        state = x
    return total


for (case, ans) in tests:
    assert follow(case) == ans


# %%

ans1 = follow(data_string)
ans1

# %% [markdown]
# ## Part 2
# Now we are supposed to rearrange thep program to get the longest program possible.

def weight(x):
    match x:
        case "r":
            return 6
        case "o":
            return 1
        case "y":
            return 2
        case "g":
            return 3
        case "b":
            return 4
        case "v":
            return 5

def follow_long(steps):
    steps = sorted(steps, key=weight, reverse=True)
    return follow(steps)


tests2 = [("rybryb", 32),
          ("vrvbvg", 33),
          ("groovyyoyo", 55),
          ("roygbvroygbvroygbv", 103)]


for (steps, ans) in tests2:
    assert follow_long(steps) == ans


ans2 = follow_long(data_string)
ans2
