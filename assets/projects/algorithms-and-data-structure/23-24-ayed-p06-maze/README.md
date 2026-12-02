# Lab 6: maze

Algorithms and Data Structure, Universidad de La Laguna, 2023–2024.

A maze stored in a matrix and solved recursively with backtracking. The program prints the maze and, when it finds one, the way out.

## Layout

- `Makefile`: build rules.
- `src/`: C++ source code.
- `data/`: sample input files.

`src/test_maze_t.cpp` is an alternative version of `maze_t.cpp`. It is not part of the build.

## Build

Requires `g++` with C++17 support and `make`. From this folder:

```shell
make        # builds ./main_maze_t
make clean  # removes the binary
```

## Run

```shell
./main_maze_t < data/data_maze_1.txt
```

`data/data_maze_fail.txt` is a maze with no way out.
