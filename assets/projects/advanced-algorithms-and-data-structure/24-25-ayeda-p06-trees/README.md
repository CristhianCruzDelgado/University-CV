# Lab 6: trees

Advanced Algorithms and Data Structure, Universidad de La Laguna, 2024–2025.

Binary trees, binary search trees and AVL trees with rotations, with a menu to insert, search and show keys.

## Layout

- `Makefile`: build rules.
- `src/`: C++ source code.
- `data/`: sample input files.

## Build

Requires `g++` with C++17 support and `make`. From this folder:

```shell
make        # builds ./tree
make clean  # removes the binary
```

## Run

```shell
./tree -ab <abb|avl> -init <manual|random <size>|file <size> <input file>> [-trace <y|n>]
```

Example:

```shell
./tree -ab avl -init file 5 data/input.txt -trace y
```
