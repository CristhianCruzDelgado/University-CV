# Practice 06: Maximum Diversity Problem with branch and bound

Maximum Diversity Problem (MDP).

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

## Instance description

See `docs/instance-MDP.md`

## Available instances

See `instances/`

## Available algortihms

> Brute Force

> Greedy

> Branch and Bound

## Solution description

See `docs/solution-MDP.md`

## Run code

1. mkdir build
2. cd build
3. cmake ..
4. make
5. /maximum-diversity-problem-solver -h|--help

## Other information

This code was developed by 
* [Cristhian Adoney Cruz Delgado](https://github.com/CristhianCruzDelgado)

Contact emails 
* <alu0101648293@ull.edu.es>

This code was designed for Design and Analysis of Algorithms, \
a subject of the Computer Engineering degree, \
that is studied at the Universidad de La Laguna.

_28 April 2026_
