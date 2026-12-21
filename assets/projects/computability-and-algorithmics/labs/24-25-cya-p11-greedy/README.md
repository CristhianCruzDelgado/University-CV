# Lab 11: Euclidean minimum spanning tree with a greedy algorithm

Computability and Algorithmics, Universidad de La Laguna, 2024–2025.

A C++ program that reads points from the standard input and writes the Euclidean minimum spanning tree of a set of points in the plane, built with a greedy algorithm, and its total length. It can also export the result to Graphviz.

## Layout

- `Makefile`: build rules.
- `src/`: C++ source code.
- `data/input*.txt`: example sets of points: the number of points, then one point per line.
- `data/output*.txt`: the result for each input.
- `data/output*.dot`, `data/output*.pdf`: the result in Graphviz and drawn as a PDF.

## Build

Requires `g++` with C++17 support and `make`. From this folder:

```shell
make        # builds ./p11_greedy
make clean  # removes the binary
```

## Run

```shell
./p11_greedy < data/input1.txt
./p11_greedy -d result.dot < data/input1.txt
dot -Tpdf result.dot -o result.pdf   # draws it with Graphviz
```
