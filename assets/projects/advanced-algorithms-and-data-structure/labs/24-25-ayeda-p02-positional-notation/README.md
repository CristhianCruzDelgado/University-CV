# Lab 2: positional notation

Advanced Algorithms and Data Structure, Universidad de La Laguna, 2024–2025.

The big number classes turned into class templates on the base (2, 8, 10 or 16), with a new `BigRational` class for fractions.

## Layout

- `Makefile`: build rules.
- `src/`: C++ source code.
- `data/`: sample input files.

## Build

Requires `g++` with C++17 support and `make`. From this folder:

```shell
make        # builds ./big_nums
make clean  # removes the binary
```

## Run

```shell
./big_nums data/input.txt output.txt
```

The input file gives the base and two rationals. `data/output.txt` is a sample result.
