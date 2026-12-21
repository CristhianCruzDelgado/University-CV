# Lab 11: files and Visual Studio Code

Fundamentals of Computer Science, Universidad de La Laguna, 2023–2024.

C++ exercises that read and write files: vowels and consonants, rotated vowels, lines, a finite automaton read from a file and encryption.

## Layout

- `docs/p11-assignment.md`: the assignment statement.
- `src/`: one folder per exercise. Folders named `jutge-…` solve problems from the Jutge.org judge and include the problem statement; `exercism-…` folders solve Exercism exercises.

## Build

Each exercise builds on its own. From its folder, run:

```sh
cmake -S . -B build && cmake --build build
```
