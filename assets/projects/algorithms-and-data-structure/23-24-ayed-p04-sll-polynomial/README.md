# Lab 4: polynomials with singly linked lists

Algorithms and Data Structure, Universidad de La Laguna, 2023–2024.

Sparse polynomials stored in a singly linked list (`sll_t`), built from dense vectors, with evaluation, comparison and sum.

## Layout

- `Makefile`: build rules.
- `src/`: C++ source code.
- `data/`: sample input files.

## Build

Requires `g++` with C++17 support and `make`. From this folder:

```shell
make        # builds ./main_sllpolynomial
make clean  # removes the binary
```

## Run

```shell
./main_sllpolynomial < data/data_sllpolynomial.txt
```
