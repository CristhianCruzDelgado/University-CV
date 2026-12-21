# Lab 12: convex hull with divide and conquer

Computability and Algorithmics, Universidad de La Laguna, 2024–2025.

A C++ program that reads points from the standard input and writes the convex hull of a set of points in the plane, found with QuickHull, a divide and conquer algorithm. It can also export the result to Graphviz.

## Layout

- `Makefile`: build rules.
- `src/`: C++ source code.
- `data/input*.txt`: example sets of points: the number of points, then one point per line.
- `data/output*.txt`: the result for each input.
- `data/output*.dot`, `data/output*.pdf`: the result in Graphviz and drawn as a PDF.

## Build

Requires `g++` with C++17 support and `make`. From this folder:

```shell
make        # builds ./p12_divide_conquer
make clean  # removes the binary
```

## Run

```shell
./p12_divide_conquer < data/input1.txt
./p12_divide_conquer -d result.dot < data/input1.txt
dot -Tpdf result.dot -o result.pdf   # draws it with Graphviz
```
