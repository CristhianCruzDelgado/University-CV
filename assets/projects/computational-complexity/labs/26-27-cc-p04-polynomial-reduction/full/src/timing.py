"""Running-time measurement of the SAT -> 3-SAT reduction.

The input size is n = number of variables + number of literals.
The reduction is linear, so the time divided by n should stay roughly
constant as n grows: doubling the input should roughly double the time.
"""

import random
import timeit

from src.reduction import reduce_sat_to_3sat


def instance_size(instance: dict) -> int:
    """Number of variables plus number of literals."""
    return instance["num_vars"] + sum(len(clause) for clause in instance["clauses"])


def time_reduction(instance: dict) -> float:
    """Best time, in seconds, of three runs of the reduction.

    timeit disables the garbage collector while timing, so its pauses do not
    distort the measurement.
    """
    return min(timeit.repeat(lambda: reduce_sat_to_3sat(instance), number=1, repeat=3))


def random_instance(num_clauses: int) -> dict:
    """Random CNF formula with clauses of 1 to 10 literals."""
    num_vars = num_clauses // 2
    clauses = [
        [random.choice((1, -1)) * random.randint(1, num_vars) for _ in range(random.randint(1, 10))]
        for _ in range(num_clauses)
    ]
    return {"num_vars": num_vars, "clauses": clauses}


def benchmark() -> None:
    """Time the reduction on random instances whose size doubles each step."""
    print(f"{'n':>10} {'time (ms)':>10} {'ns / n':>8}")
    for num_clauses in (1_000, 2_000, 4_000, 8_000, 16_000, 32_000, 64_000):
        instance = random_instance(num_clauses)
        n = instance_size(instance)
        seconds = time_reduction(instance)
        print(f"{n:>10} {seconds * 1e3:>10.2f} {seconds / n * 1e9:>8.0f}")
