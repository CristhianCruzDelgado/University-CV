# Lab 12: introduction to object-oriented programming and debugging

Fundamentals of Computer Science, Universidad de La Laguna, 2023–2024.

C++ classes for points, circles, complex numbers, dates and a basketball team, an Exercism exercise, and debugging with Visual Studio Code.

## Layout

- `docs/p12-assignment.md`: the assignment statement.
- `src/`: one folder per exercise. Folders named `jutge-…` solve problems from the Jutge.org judge and include the problem statement; `exercism-…` folders solve Exercism exercises.

## Build

Each exercise builds on its own. From its folder, run:

```sh
make
cmake -S . -B build && cmake --build build
```
