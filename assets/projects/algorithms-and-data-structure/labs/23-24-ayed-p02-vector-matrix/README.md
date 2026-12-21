# Lab 2: vectors and matrices

Algorithms and Data Structure, Universidad de La Laguna, 2023–2024.

Class templates `vector_t` and `matrix_t`, used with `double` and with the `rational_t` class from lab 1: rational arithmetic, the scalar product of two vectors and the product of two matrices.

## Layout

- `Makefile`: build rules.
- `src/`: C++ source code.
- `data/`: sample input.

## Build

Requires `g++` with C++17 support and `make`. From this folder:

```shell
make        # builds ./main_p2
make clean  # removes the binary
```

## Run

```shell
./main_p2 < data/data_p2.txt
```

The input holds two vectors of reals, two vectors of rationals (each rational as numerator and denominator) and two matrices. Each vector starts with its size and each matrix with its rows and columns.
