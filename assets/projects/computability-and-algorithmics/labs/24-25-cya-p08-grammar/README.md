# Lab 8: grammar to Chomsky Normal Form

Computability and Algorithmics, Universidad de La Laguna, 2024–2025.

A C++ program that reads a context-free grammar and writes an equivalent grammar in Chomsky Normal Form.

## Layout

- `Makefile`: build rules.
- `src/`: C++ source code. `p08_grammar_to_CNF.cc` holds the `main` function that the `Makefile` builds.
- `data/input.gra`: example grammar: terminals, nonterminals, start symbol and productions.
- `data/output.gra`: the grammar in Chomsky Normal Form.
- `p08-assignment.pdf`: statement, in Spanish.

## Build

Requires `g++` with C++17 support and `make`. From this folder:

```shell
make        # builds ./p08_grammar_to_CNF
make clean  # removes the binary
```

## Run

```shell
./p08_grammar_to_CNF data/input.gra output.gra
./p08_grammar_to_CNF --help
```
