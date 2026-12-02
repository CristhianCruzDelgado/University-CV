# Lab 4: hash search

Advanced Algorithms and Data Structure, Universidad de La Laguna, 2024–2025.

A hash table of NIF keys with open hashing (dynamic sequences) or closed hashing (static blocks), several dispersion functions and several exploration functions.

## Layout

- `Makefile`: build rules.
- `src/`: C++ source code.
- `data/`: sample input files.

## Build

Requires `g++` with C++17 support and `make`. From this folder:

```shell
make        # builds ./scatter_search
make clean  # removes the binary
```

## Run

```shell
# Open hashing
./scatter_search -ts <table size> -fd <dispersion> -hash open -ks <keys> <output file>
# Closed hashing
./scatter_search -ts <table size> -fd <dispersion> -hash close -bs <block size> -fe <exploration> -ks <keys> <output file>
```

- Dispersion functions: `Module`, `BasedOnSum`, `Pseudorandom`.
- Exploration functions: `Lineal`, `Quadratic`, `DoubleDispersion`, `Redispersion`.

Example:

```shell
./scatter_search -ts 11 -fd Module -hash close -bs 2 -fe Lineal -ks 5 output.txt
```
