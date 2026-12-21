# Lab 4: C++ code analyzer with regular expressions

Computability and Algorithmics, Universidad de La Laguna, 2024–2025.

A program that reads a C++ source file and, with regular expressions, finds its description, its variables, its loops, whether it has a `main` function and its comments, and writes a summary with the line of each one.

## Layout

- `Makefile`: build rules.
- `src/`: C++ source code.
- `data/code.cc`: example program to analyze.
- `data/codescheme.txt`: summary of `src/scheme.cc`, written by the program.
- `p04-assignment.pdf`: statement, in Spanish.

## Build

Requires `g++` with C++17 support and `make`. From this folder:

```shell
make        # builds ./p04_code_analyzer
make clean  # removes the binary
```

## Run

```shell
./p04_code_analyzer data/code.cc summary.txt
./p04_code_analyzer --help
```
