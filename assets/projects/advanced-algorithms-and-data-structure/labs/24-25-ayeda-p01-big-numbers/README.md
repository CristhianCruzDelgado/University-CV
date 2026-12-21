# Lab 1: big numbers

Advanced Algorithms and Data Structure, Universidad de La Laguna, 2024–2025.

Classes `BigUnsigned` and `BigInteger` for unsigned and signed integers of any size, with comparison, increment, decrement and the `+`, `-`, `*`, `/` and `%` operators.

## Layout

- `Makefile`: build rules.
- `src/`: C++ source code.

## Build

Requires `g++` with C++17 support and `make`. From this folder:

```shell
make        # builds ./big_nums
make clean  # removes the binary
```

## Run

```shell
./big_nums --help
./big_nums u 123 456   # unsigned numbers
./big_nums i -123 456  # integers
```
