# Lab 3: big number calculator

Advanced Algorithms and Data Structure, Universidad de La Laguna, 2024–2025.

A `BigNumber` class hierarchy over unsigned, integer and rational numbers, with exception handling, and a calculator that evaluates expressions in reverse Polish notation.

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

The input file gives the base, the numbers and the expressions to evaluate. `data/output.txt` is a sample result.
