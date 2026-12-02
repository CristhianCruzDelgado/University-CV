# Lab Assignment 10. `std::string`, `std::array`, `std::vector`. Test-Driven Development. Exercism.

Fundamentals of Computer Science (*Informática Básica*), Bachelor's Degree in Computer Engineering, Universidad de La Laguna, 2023–2024.

## Contents

- `docs/p10-assignment.md`: the assignment statement.
- `src/`: one folder per exercise. Folders named `jutge-…` solve problems from the Jutge.org judge and include the problem statement; `exercism-…` folders solve Exercism exercises.

## Build

Each exercise builds on its own. From its folder, run:

```sh
make
cmake -S . -B build && cmake --build build
```
