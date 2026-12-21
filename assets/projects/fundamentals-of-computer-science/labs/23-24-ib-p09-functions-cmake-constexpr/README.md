# Lab 9: functions, CMake and constant expressions

Fundamentals of Computer Science, Universidad de La Laguna, 2023–2024.

C++ exercises with functions and constant expressions: the scalar product, vowels, polynomials, an approximate root and the hypotenuse, plus Jutge.org problems and a Fibonacci library built with CMake.

## Layout

- `docs/p09-assignment.md`: the assignment statement.
- `src/`: one folder per exercise. Folders named `jutge-…` solve problems from the Jutge.org judge and include the problem statement; `exercism-…` folders solve Exercism exercises.

## Build

Each exercise builds on its own. From its folder, run:

```sh
cmake -S . -B build && cmake --build build
```
