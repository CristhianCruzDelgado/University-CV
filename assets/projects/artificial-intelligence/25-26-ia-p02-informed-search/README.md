# Lab 2: informed search

Artificial Intelligence, Universidad de La Laguna, 2025–2026.

A* search to cross a maze, with Manhattan and Euclidean heuristics. The maze can also change while the agent moves through it: cells turn into walls or free cells with the given probabilities.

## Layout

- `Makefile`: build rules.
- `src/`: C++ source code.
- `data/`: sample mazes and outputs.
- `p02-report.pdf`: lab report, in Spanish.

## Build

Requires `g++` with C++17 support and `make`. From this folder:

```shell
make        # builds ./informed_search
make clean  # removes the binary
```

## Run

```shell
./informed_search <maze file> <output file> <zero probability> <one probability> <one proportion> <retries>
```

- Zero and one probability: from 0.0 to 1.0.
- One proportion: from 0 to 100.
- Retries: number of unsuccessful retries allowed.

Example:

```shell
./informed_search data/maze-1.txt output.txt 0.1 0.1 25 5
```

The program then asks whether to change the entry and the exit of the maze.
