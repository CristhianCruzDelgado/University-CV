# Lab 1: algorithm analysis

Algorithm Design and Analysis, Universidad de La Laguna, 2025–2026. Made in pairs.

Matrix multiplication with interchangeable strategies, built with the Strategy pattern, and time measurements to compare them. The assignment statement and the report are in `docs/`.

## Implementation

Two random matrices are multiplied with two strategies:
1. Iterating by rows.
2. Iterating by columns.

The program repeats the multiplication the given number of times and prints the time each strategy takes, in nanoseconds.

## Run code

1. mkdir build
2. cd build
3. cmake ..
4. make
5. ./AlgorithmAnalysis m1 n1 m2 n2 iterations

`m1` and `n1` are the rows and columns of matrix 1, `m2` and `n2` those of matrix 2, and `iterations` the number of analysis iterations. Every value must be lower than 9999. Example: `./AlgorithmAnalysis 100 100 100 100 10`.

## Other information

This code was developed by 
* [Cristhian Adoney Cruz Delgado](https://github.com/CristhianCruzDelgado)

Contact emails 
* <alu0101648293@ull.edu.es>

This code was designed for Design and Analysis of Algorithms, \
a subject of the Computer Engineering degree, \
that is studied at the Universidad de La Laguna.

_3 Feb 2026_
