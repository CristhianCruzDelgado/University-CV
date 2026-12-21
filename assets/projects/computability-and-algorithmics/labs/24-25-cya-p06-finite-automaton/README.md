# Lab 6: finite automaton simulator

Computability and Algorithmics, Universidad de La Laguna, 2024–2025.

A C++ simulator of finite automata. It reads the definition of an automaton and a file of strings, and decides whether the automaton accepts each string.

## Layout

- `Makefile`: build rules.
- `src/`: C++ source code.
- `data/input1.fa`, `data/input2.fa`: example automata: alphabet, number of states, start state, and one line per state with whether it accepts and its transitions.
- `data/input.txt`: strings to test, one per line. `&` is the empty string.
- `p06-assignment.pdf`: statement, in Spanish.

## Build

Requires `g++` with C++17 support and `make`. From this folder:

```shell
make        # builds ./p06_finite_automaton_simulator
make clean  # removes the binary
```

## Run

```shell
./p06_finite_automaton_simulator data/input1.fa data/input.txt
./p06_finite_automaton_simulator --help
```

The program writes `--- Accepted` or `--- Rejected` after each string of the strings file, so work on a copy to keep the original.
