# Lab 5: sorting

Advanced Algorithms and Data Structure, Universidad de La Laguna, 2024–2025.

Quadratic and logarithmic sorting algorithms on a sequence of NIF keys, with an optional trace of each step.

## Layout

- `Makefile`: build rules.
- `src/`: C++ source code.
- `data/`: sample input files.

## Build

Requires `g++` with C++17 support and `make`. From this folder:

```shell
make        # builds ./sort
make clean  # removes the binary
```

## Run

```shell
./sort -size <size> -ord <algorithm> -init <manual|random|file> [input file] -trace <y|n>
```

Algorithms: `InsertionSort`, `SelectionSort`, `BubbleSort`, `ShakeSort`, `HeapSort`, `QuickSort`, `ShellSort`.

Example:

```shell
./sort -size 5 -ord QuickSort -init file data/input.txt -trace y
```
