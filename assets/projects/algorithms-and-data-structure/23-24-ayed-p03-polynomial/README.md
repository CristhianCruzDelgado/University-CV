# Lab 3: polynomials

Algorithms and Data Structure, Universidad de La Laguna, 2023–2024.

Polynomials stored as dense vectors and as sparse vectors of index–value pairs, with evaluation and comparison.

## Layout

- `Makefile`: build rules.
- `src/`: C++ source code.
- `data/`: sample input files.

## Build

Requires `g++` with C++17 support and `make`. From this folder:

```shell
make        # builds ./main_polynomial
make clean  # removes the binary
```

## Run

```shell
./main_polynomial < data/data_polynomial2.txt
```

`data/data_polynomial2.out` holds the expected output for that input.
