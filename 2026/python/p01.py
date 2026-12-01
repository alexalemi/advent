# Advent of Code 2026 - Day 1

import math
from pathlib import Path

INPUT = Path.home() / "projects/advent/2026/input/01.txt"
with open(INPUT) as f:
    data_string = f.read()

test_string = """57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76"""

# %% 
# ## Parsing
#   We need to find the three most commonly occuring numbers in the list
#   and multiply them together.
# %%

def parse(s: str) -> list[int]:
    data = []
    for part in s.split():
        data.append(int(part))
    return data

# %%

data = parse(data_string)
test_data = parse(test_string)

# %% 
# Now we have all of the numbers as a list of integers, now we can solve the actual problem.
# %%

test_data


# %%
# ## Dictionaries
# Dictionaries are a fundamental data type in a lot of languages, they are also known as maps or hash maps. They are "key-value" stores, they associate a _value_ with every _key_.

def frequencies(lst: list[int]) -> dict[int, int]:
    freqs = {}
    for num in lst:
        freqs[num] = 1 + freqs.get(num, 0)
    return freqs


def most_common(counts: dict[int, int]) -> int:
    max_num = None
    max_count = 0
    for (num, count) in counts.items():
        if count > max_count:
            max_num = num
            max_count = count
    return max_num



def part1(data: list[int]) -> int:
    freqs = frequencies(data)

    top_num = most_common(freqs)
    del freqs[top_num]

    second_num = most_common(freqs)
    del freqs[second_num]

    third_num = most_common(freqs)

    return top_num * second_num * third_num


assert part1(test_data) == 186276, "Part 1 test failed!"
    
# %%

ans1 = part1(data)
ans1


# %%
# ## Part 2
# Now we need the least common numbers


def least_common(counts: dict[int, int]) -> int:
    min_num = None
    min_count = math.inf
    for (num, count) in counts.items():
        if count < min_count:
            min_num = num
            min_count = count
    return min_num

def part2(data: list[int]) -> int:
    freqs = frequencies(data)

    top_num = least_common(freqs)
    del freqs[top_num]

    second_num = least_common(freqs)
    del freqs[second_num]

    third_num = least_common(freqs)

    return top_num * second_num * third_num


assert part2(test_data) == 193050, "Part 2 test failed!"

# %%

ans2 = part2(data)
ans2

