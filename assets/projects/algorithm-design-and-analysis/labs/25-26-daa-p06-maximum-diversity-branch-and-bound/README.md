# Lab 6: Maximum Diversity Problem with branch and bound

Algorithm Design and Analysis, Universidad de La Laguna, 2025–2026.

The Maximum Diversity Problem (MDP), solved by brute force, with a greedy algorithm and with branch and bound.

## Layout

- `CMakeLists.txt`: build rules.
- `include/`, `src/`: C++ source code.
- `instances/`: the instances, `max_div_<n>_<K>.txt`, with `n` elements of `K` coordinates.
- `docs/instance-mdp.md`: format of an instance.
- `docs/solution-mdp.md`: format of a solution.
- `docs/p06-assignment.pdf`: statement, in Spanish.
- `docs/p06-report.md`: report, in Spanish.

## Problem description

In the **Maximum Diversity Problem**, the objective is to find the subset of elements with maximum diversity from a given set of elements.

Let $S = \{s_1, s_2, \dots, s_n\}$ be a set of $n$ elements, where each element $s_i$ is a vector $s_i = (s_{i1}, s_{i2}, \dots, s_{iK})$. Let $d_{ij}$ be the distance between elements $i$ and $j$. If $m < n$ is the size of the subset being sought, the problem can be formulated as:

Maximize:

$$z = \sum_{i=1}^{n-1} \sum_{j=i+1}^n d_{ij} x_i x_j$$

Subject to:

$$\sum_{i=1}^n x_i = m$$
$$x_i \in \{0, 1\}, \quad i = 1, 2, \dots, n$$

Where:

$$
x_i = \begin{cases} 
1 & \text{if } s_i \text{ belongs to the solution} \\ 
0 & \text{otherwise} 
\end{cases}
$$

## Algorithms

- Brute force.
- Greedy.
- Branch and bound.

## Build

Requires CMake and a C++ compiler. From this folder:

```shell
cmake -S . -B build
cmake --build build
```

## Run

From the `instances/` folder, with `-m` the size of the subset:

```shell
../build/maximum-diversity-problem-solver max_div_15_2.txt -m 3
../build/maximum-diversity-problem-solver --help
```
