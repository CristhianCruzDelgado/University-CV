# Lab 10: strings, arrays and vectors, test-driven development and Exercism

Fundamentals of Computer Science, Universidad de La Laguna, 2023–2024.

C++ exercises with `std::string`, `std::array` and `std::vector`, and an Exercism exercise solved test first.

## Layout

- `docs/p10-assignment.md`: the assignment statement.
- `src/`: one folder per exercise. Folders named `jutge-…` solve problems from the Jutge.org judge and include the problem statement; `exercism-…` folders solve Exercism exercises.

## Build

Each exercise builds on its own. From its folder, run:

```sh
make
cmake -S . -B build && cmake --build build
```
