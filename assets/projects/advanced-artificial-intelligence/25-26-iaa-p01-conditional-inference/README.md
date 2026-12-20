# Lab 1: conditional inference

Advanced Artificial Intelligence, Universidad de La Laguna, 2025–2026.

Labs 1 to 5 of this subject solve exercises taken from the different problem sheets of the course.

A program that loads a joint probability distribution over N binary variables, from a CSV file or generated at random, and computes the conditional probability of the variables of interest given the values of the conditioned variables. It prints the result and the execution time. Made in pairs.

## Layout

- `Makefile`: build rules.
- `src/conditional-inference.cc`: first version.
- `src/conditional-inference-modified.cc`: modified version, which also asks for the values of the variables of interest.
- `docs/p01-report.pdf`: lab report, in Spanish, with the execution times for different numbers of variables.
- `data/input.csv`: a joint distribution of three variables, one row per combination.

## Build

Requires `g++` with C++17 support and `make`. From this folder:

```shell
make        # builds both versions
make clean  # removes the binaries
```

## Run

Run the programs from this folder, so they find `data/input.csv`:

```shell
./conditional-inference
./conditional-inference-modified
```

The program asks, in Spanish, how to load the distribution (`leer CSV` or `generar aleatoriamente`), then for the conditioned variables and the variables of interest.
