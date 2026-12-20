# Practice 01: pushdown automaton

Computational Complexity, Universidad de La Laguna, 2026–2027.

A simulator of nondeterministic pushdown automata that accept by **empty stack**. It reads the definition of an automaton from a file, checks it, and tests words given by the keyboard or in a file, with an optional trace of the computation.

## Problem description

A pushdown automaton is a 7-tuple

$$M = (Q, \Sigma, \Gamma, \delta, q_0, Z_0, F)$$

with a finite set of states $Q$, an input alphabet $\Sigma$, a stack alphabet $\Gamma$, an initial state $q_0 \in Q$, an initial stack symbol $Z_0 \in \Gamma$, accepting states $F \subseteq Q$, and the transition function

$$\delta: Q \times (\Sigma \cup \{\varepsilon\}) \times \Gamma \rightarrow \mathcal{P}(Q \times \Gamma^*)$$

This program accepts by empty stack, so it does not use $F$: a word is accepted if some computation consumes it completely and empties the stack.

## Design

Each class has a single responsibility:

- `Symbol`, `Alphabet`, `Word`, `Transition`: the basic elements.
- `PushdownAutomaton`: the definition. Its constructor checks that it is valid, so an invalid automaton cannot exist.
- `PushdownAutomatonReader`: builds the automaton from a file.
- `Configuration`: an instantaneous description, with the state, the rest of the word and the stack.
- `PushdownAutomatonSimulator`: searches the configurations in depth. It remembers the visited ones and has a limit, so epsilon loops do not hang it.
- `SimulationObserver`: what wants to know the steps of a simulation. `TraceWriter` prints them and `SilentObserver` ignores them, so the simulator does not know about the trace.
- `Arguments`, `PushdownAutomatonApp`: the command line and the program itself.

## Layout

- `include/`, `src/`: the code.
- `data/`: example automata. Epsilon is written as `.`.
- `tests/`: words and invalid definitions used by CTest.
- `docs/p01-assignment.pdf`: statement, in Spanish.

## Run code

Requires CMake and a C++17 compiler. From this folder:

```shell
cmake -S . -B build
cmake --build build
ctest --test-dir build   # runs the tests
./build/pushdown-automaton -config data/anbn.txt -trace y
```

| Option | Description |
|---|---|
| `-config <file>` | Definition of the automaton |
| `-trace <y\|n>` | Whether the trace is written |
| `-in <file>` | Words to test, one per line. By default, the keyboard |
| `-out <file>` | File for the trace. By default, the screen |
| `-help` | Shows the options |

## Other information

This code was developed by:

- [Cristhian Adoney Cruz Delgado](https://github.com/CristhianCruzDelgado)

_18 September 2026_
