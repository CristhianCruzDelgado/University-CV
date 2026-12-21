# Lab 5: stacks and queues

Algorithms and Data Structure, Universidad de La Laguna, 2023–2024.

A stack and a queue built on a doubly linked list (`dll_t`), used by a calculator that evaluates expressions in reverse Polish notation.

## Layout

- `Makefile`: build rules.
- `src/`: C++ source code.
- `data/`: sample input files.

## Build

Requires `g++` with C++17 support and `make`. From this folder:

```shell
make        # builds ./main_rpn_t
make clean  # removes the binary
```

## Run

```shell
./main_rpn_t < data/data_rpn_t_1.txt
```

The program prints each step of the evaluation and the final result.
