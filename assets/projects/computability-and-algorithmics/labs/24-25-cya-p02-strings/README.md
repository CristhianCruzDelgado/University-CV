# Lab 2: strings

Computability and Algorithmics, Universidad de La Laguna, 2024–2025.

C++ classes for symbols, alphabets, strings and languages. The program reads one string and its alphabet per line and writes, for each one, the result of the operation asked for.

## Layout

- `Makefile`: build rules.
- `src/`: C++ source code.
- `data/filein.txt`: example input, one alphabet and string per line. `&` is the empty string.
- `data/fileout.txt`: example output.
- `p02-assignment.pdf`: statement, in Spanish.

## Build

Requires `g++` with C++17 support and `make`. From this folder:

```shell
make        # builds ./p02_strings
make clean  # removes the binary
```

## Run

```shell
./p02_strings data/filein.txt data/fileout.txt reverse
./p02_strings --help
```

The last argument is the operation: `alphabet`, `length`, `reverse`, `prefixes` or `sufixes`.
