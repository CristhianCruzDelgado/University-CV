# Lab 4: programming paradigms

Programming Languages and Paradigms, Universidad de La Laguna, 2025–2026.

Compilers and interpreters of an imperative, a functional and a logic programming language, installed and used to write the same program: the mean, mode, median and standard deviation of a list of numbers.

## Layout

- `imperative/statistics.cc`: C++.
- `functional/statistics.hs`: Haskell.
- `logic/statistics.pl`: Prolog.
- `docs/p04-assignment.pdf`: statement, in Spanish.

## Run

Requires `g++`, GHC and SWI-Prolog. From this folder:

```shell
g++ imperative/statistics.cc -o statistics && ./statistics
runghc functional/statistics.hs
swipl logic/statistics.pl
```
