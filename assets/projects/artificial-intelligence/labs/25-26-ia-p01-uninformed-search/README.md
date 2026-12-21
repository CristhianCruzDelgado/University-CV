# Lab 1: uninformed search

Artificial Intelligence, Universidad de La Laguna, 2025–2026.

Breadth-first search (BFS) and depth-first search (DFS) on a weighted graph read from a file. The program writes the generated and inspected nodes, the path and its cost.

## Layout

- `Makefile`: build rules.
- `src/`: C++ source code.
- `data/`: sample graphs.
- `p01-assignment.pdf`: lab statement, in Spanish.

## Build

Requires `g++` with C++17 support and `make`. From this folder:

```shell
make        # builds ./uninformed_search
make clean  # removes the binary
```

## Run

```shell
./uninformed_search <BFS|DFS> <start node> <goal node> <graph file> <output file>
```

Example:

```shell
./uninformed_search BFS 1 4 data/graph01.txt output.txt
```
