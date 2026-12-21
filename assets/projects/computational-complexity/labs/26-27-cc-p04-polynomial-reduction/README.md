# Lab 4: polynomial reduction from SAT to 3-SAT

Computational Complexity, Universidad de La Laguna, 2026–2027. Made in a group of 4.

A command-line tool that reads a SAT instance in CNF, applies the classic polynomial-time reduction **SAT ≤ₚ 3-SAT**, and writes the resulting 3-SAT instance in JSON.

The code comes in two versions that share the data, the documents and this README:

- `full/`: the reduction, plus the check of the equivalence of both instances with a SAT solver, the running time and the graphs.
- `light/`: only the reduction, with `jsonschema` as its only dependency.

## Overview

The program performs three steps:

1. **Read** a SAT instance (a CNF formula) from a JSON file.
2. **Reduce** it to an equivalent 3-SAT instance using the reduction algorithm.
3. **Write** the resulting instance as a JSON file.

The reduction preserves satisfiability: the original formula is satisfiable **if and only if** the generated 3-SAT formula is satisfiable. It runs in linear time with respect to the size of the input, so it is a valid polynomial-time reduction.

## The Reduction

Each clause is transformed independently, depending on its number of literals `k`. Every `y` below is a **fresh variable** that does not appear anywhere else in the formula.

| Clause size | Original clause | Resulting clauses |
|---|---|---|
| `k = 1` | `(l1)` | `(l1 ∨ y1 ∨ y2)`, `(l1 ∨ ¬y1 ∨ y2)`, `(l1 ∨ y1 ∨ ¬y2)`, `(l1 ∨ ¬y1 ∨ ¬y2)` |
| `k = 2` | `(l1 ∨ l2)` | `(l1 ∨ l2 ∨ y1)`, `(l1 ∨ l2 ∨ ¬y1)` |
| `k = 3` | `(l1 ∨ l2 ∨ l3)` | Unchanged |
| `k > 3` | `(l1 ∨ l2 ∨ ... ∨ lk)` | `(l1 ∨ l2 ∨ y1)`, `(¬y1 ∨ l3 ∨ y2)`, `(¬y2 ∨ l4 ∨ y3)`, ..., `(¬y(k-3) ∨ l(k-1) ∨ lk)` |

Properties:

- A clause with `k` literals produces at most `max(4, k - 2)` clauses and at most `k - 3` new variables (for `k > 3`).
- Every clause in the output has **exactly 3 literals**.
- Clauses are assumed to contain at least one literal (an empty clause makes the formula trivially unsatisfiable).

## Layout

- `full/main.py`: entry point of the full version, read → reduce → write, with the options below.
- `full/src/`: `io_utils.py` (reads, checks and writes JSON), `reduction.py` (the algorithm), `verify.py` (equivalence check with PySAT), `timing.py` (running time and benchmark) and `visualize.py` (graphs).
- `full/schemas/cnf_schema.json`: JSON Schema that the input must follow.
- `full/requirements.txt`: dependencies of the full version.
- `light/main.py`, `light/src/`: the light version, with `io_utils.py` and `reduction.py` only. It checks the input by hand instead of with the JSON Schema.
- `data/input/`, `data/output/`: sample SAT instances and the 3-SAT instances generated from them. Both versions produce the same output.
- `docs/figures/`: generated graphs.
- `docs/p04-report.pdf`, `docs/p04-slides.pdf`: report and slides, in Spanish.

## Dependencies

| Package | Purpose | Required |
|---|---|---|
| Python >= 3.9 | Runtime | Yes |
| `jsonschema` | Validate the input format | Yes, in both versions |
| `python-sat` | SAT solver used for the equivalence check | Only for `--verify` |
| `networkx` | Build the variable-clause graphs | Only for `--plot` |
| `matplotlib` | Draw and save the graphs as images | Only for `--plot` |

## Installation

```shell
python3 -m venv venv
source venv/bin/activate
pip install -r full/requirements.txt
```

The light version only needs `pip install jsonschema`.

## Data Format

Input and output instances use the same JSON structure:

```json
{
  "num_vars": 4,
  "clauses": [[1, -2], [1, 2, -3, 4]]
}
```

- `num_vars`: number of variables.
- `clauses`: list of clauses in CNF. Each clause is a list of non-zero integers.
  - A positive integer `i` represents the variable.
  - A negative integer `-i` represents its negation.

## Usage

Run the commands from this folder.

```shell
python3 full/main.py <input_file> [-o <output_file>] [--plot] [--verify] [--time]
python3 full/main.py --benchmark
python3 light/main.py <input_file> [-o <output_file>]
```

The light version only accepts `input_file` and `-o`.

| Argument | Description |
|---|---|
| `input_file` | Path to the input SAT instance. |
| `-o`, `--output` | Path of the output 3-SAT instance. If omitted, the result is printed to standard output. |
| `--plot` | Save graph images of both instances in `docs/figures/`. |
| `--verify` | Check with a SAT solver that both instances are equisatisfiable. |
| `--time` | Measure the running time of the reduction on the input instance. |
| `--benchmark` | Time the reduction on random instances of increasing size (no input file needed). |

**Typical run**

```shell
python3 full/main.py data/input/example_sat_1.json -o data/output/example_3sat_1.json --plot --verify
python3 light/main.py data/input/example_sat_1.json -o data/output/example_3sat_1.json
```

## Visualization

Each instance is drawn as a **bipartite variable-clause graph**:

- One node per variable and one node per clause.
- One edge for each literal occurrence in a clause.
  - **Solid line:** positive literal.
  - **Dashed line:** negated literal.
- Two figures are produced: the original SAT instance and the resulting 3-SAT instance.
- Variables introduced by the reduction are shown in a different color, so it is easy to see what the algorithm added.

Images are saved in the `docs/figures/` directory, wherever the program is run from.

## Verification

With `--verify`, the program uses PySAT to solve both the original and the reduced formula and checks that:

```
SAT(original formula)  <=>  SAT(reduced formula)
```

It also checks that every clause of the output has exactly 3 literals.

## Running Time

The input size is `n = number of variables + number of literals`.

**Theory.** Each clause with `k` literals is processed once, in `O(k)` time, and produces at most 12 literals. Adding up over all clauses, the reduction runs in `O(n)` time: it is **linear**, and therefore polynomial.

**Practice.** `--time` reports `n` and the reduction time for one instance:

```shell
python3 full/main.py data/input/example_sat_1.json --time
```

`--benchmark` times the reduction on random instances whose size doubles at each step:

```shell
python3 full/main.py --benchmark
```

```
         n  time (ms)   ns / n
      5988       1.46      243
     12087       2.85      236
     23807       5.96      250
     47790      14.92      312
     96154      33.41      347
    192936      70.72      367
    383786     146.34      381
```

When `n` doubles, the time roughly doubles too, and the time per input unit 
(`ns / n`) stays almost constant: the growth is linear, as expected. The small rise in `ns / n` comes from CPU cache effects, not from the algorithm. Exact values depend on the machine.

## Other information

This code was developed by:

- Adrián Castro Rodríguez
- Cristhian Adoney Cruz Delgado
- Michelangelo Da Cruz Bochicchio
- Samuel Montoya Díaz

_15 December 2026_
