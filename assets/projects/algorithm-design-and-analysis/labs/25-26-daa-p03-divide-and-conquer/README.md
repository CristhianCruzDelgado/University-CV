# Lab 3: divide and conquer

Algorithm Design and Analysis, Universidad de La Laguna, 2025–2026. Made in pairs.

Experimentation with divide and conquer: a Template Method framework with MergeSort and QuickSort (`part1/`), and employee scheduling (`part2/`). The assignment statement and the report are in `docs/`.

Both parts build with the `CMakeLists.txt` at the root of this folder. `part2/` uses [nlohmann/json](https://github.com/nlohmann/json): CMake uses the installed copy when there is one, and downloads it otherwise.

## Implementation

**Divide and Conquer** algorithms share a common structure based on four main operations:
1. Dividing the problem into subproblems.
2. Recursive calls to the algorithm.
3. Combining the solutions to the subproblems to form solutions to larger problems.
4. Solving the problem when the instance is small enough.

## Run code

1. mkdir build
2. cd build
3. cmake ..
4. make
5. ./divide-and-conquer       # part 1: MergeSort and QuickSort
6. ./planificar-empleados --help  # part 2: employee scheduling

## Other information

This code was developed by 
* [Cristhian Adoney Cruz Delgado](https://github.com/CristhianCruzDelgado)
* [Michelangelo Da Cruz Bochicchio](https://github.com/micheldacruz).

Contact emails 
* <alu0101648293@ull.edu.es>
* <alu0101651217@ull.edu.es>

This code was designed for Design and Analysis of Algorithms, \
a subject of the Computer Engineering degree, \
that is studied at the Universidad de La Laguna.

_10 Mar 2026_