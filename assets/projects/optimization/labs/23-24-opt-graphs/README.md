# Lab: graphs

Optimization, Universidad de La Laguna, 2023–2024.

A C++ program that loads a directed or undirected graph from a file and works on it from a text menu: basic information, adjacency, successor and predecessor lists, the adjacency matrix, depth-first and breadth-first traversals, minimum-cost spanning trees with Kruskal for undirected graphs, and shortest paths with the Pape and D'Esopo modification of Bellman-Ford (PDM) for directed graphs.

## Layout

- `Makefile`: build rules.
- `src/`: C++ source code.
- `data/`: sample graphs. The first line of each file gives the number of nodes, the number of arcs and `1` for a directed graph or `0` for an undirected one. Each of the next lines is an arc: origin, destination and cost.

## Build

Requires `g++` with C++17 support and `make`. From this folder:

```shell
make        # builds ./main
make clean  # removes the binary
```

## Run

```shell
./main data/graph-kruskal0.gr   # undirected graph: try option k
./main data/pdm1.gr             # directed graph: try option n
```

Without an argument, the program asks for the name of the graph file. Then choose an action from the menu by its letter, or `q` to quit.
