# Practice 02: Turing machine

Computational Complexity, Universidad de La Laguna, 2026–2027.

A simulator of deterministic multitape Turing machines, and two machines designed for it. It reads the definition of a machine from a file, checks it, and shows the tapes after testing each word.

## Problem description

A Turing machine is a 7-tuple

$$M = (Q, \Sigma, \Gamma, q_0, \square, F, \delta)$$

with a finite set of states $Q$, an input alphabet $\Sigma$, a tape alphabet $\Gamma$, an initial state $q_0 \in Q$, a blank symbol $\square \in \Gamma$, accepting states $F \subseteq Q$, and a transition function $\delta$. Of the variants in the statement, this program implements:

- **Simultaneous** writing and movement in each transition.
- Movements left (L), right (R) and **stay (S)**.
- Tapes **infinite in both directions**.

$$\delta: Q \times \Gamma^k \rightarrow Q \times (\Gamma \times \{L, R, S\})^k$$

## Definition file

One element per line, in this order: $Q$, $\Sigma$, $\Gamma$, $q_0$, the blank, $F$, the number of tapes and the transitions. Lines that start with `#` are comments. The fields are separated by blanks, and every symbol is a single character.

A transition with $k$ tapes has the state, the $k$ symbols read, the next state and, **for each tape, the symbol written followed by its movement**. It is the same order as in the formal definition:

```text
q r1 ... rk q' w1 m1 ... wk mk
```

For example, $\delta(q_0, a, \square) = (q_1, (a, R), (a, R))$ is written as:

```text
q0 a _ q1 a R a R
```

## Designed Turing machines

- **Machine 1** recognizes $L = \{a^n b^m \mid m \geq n, n > 0\}$: [definition](data/designed-tm-1.txt), [JFLAP file](data/jflap/designed-tm-1.jff).
- **Machine 2** replaces a word over {a, b} with its number of b and its number of a, in unary and separated by a blank: [definition](data/designed-tm-2.txt), [JFLAP file](data/jflap/designed-tm-2.jff).

The definition and the graph of each machine have the same transitions. The graphs show the blank as □, and the files as `_`.

![Designed Turing machine 1](docs/figures/designed-tm-1.png)
![Designed Turing machine 2](docs/figures/designed-tm-2.png)

## Design

Each class has a single responsibility:

- `Symbol`, `Alphabet`, `Movement`, `Tape`: the basic elements.
- `Transition`: what is read and, for each tape, the `TapeAction` with the symbol written and the movement.
- `TuringMachine`: the definition. Its constructor checks that it is valid and deterministic.
- `TuringMachineReader`: builds the machine from a file.
- `TuringMachineSimulator`: runs a word and returns a `SimulationResult`. A machine that reaches the limit of steps is reported as such, not as a rejection.
- `Arguments`, `TuringMachineApp`: the command line and the program itself.

## Layout

- `include/`, `src/`: the code.
- `data/`: the designed machines and other examples.
- `tests/`: words and invalid definitions used by CTest.
- `docs/p02-assignment.pdf`: statement, in Spanish.

## Run code

Requires CMake and a C++17 compiler. From this folder:

```shell
cmake -S . -B build
cmake --build build
ctest --test-dir build   # runs the tests
./build/turing-machine -config data/designed-tm-1.txt
```

| Option | Description |
|---|---|
| `-config <file>` | Definition of the machine |
| `-in <file>` | Words to test, one per line. By default, the keyboard |
| `-help` | Shows the options |

## Other information

This code was developed by:

- [Cristhian Adoney Cruz Delgado](https://github.com/CristhianCruzDelgado)

_3 October 2026_
