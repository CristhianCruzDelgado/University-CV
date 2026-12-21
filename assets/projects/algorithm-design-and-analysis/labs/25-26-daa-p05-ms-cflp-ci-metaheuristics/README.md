# Lab 5: MS-CFLP-CI with metaheuristics

Algorithm Design and Analysis, Universidad de La Laguna, 2025–2026.

The Multi-Source Capacitated Facility Location Problem with Customer Incompatibilities (MS-CFLP-CI), solved with a greedy algorithm, GRASP and GVNS.

## Layout

- `CMakeLists.txt`: build rules.
- `include/`, `src/`: C++ source code.
- `instances/`: the instances. The small ones, `wlp01.dzn` to `wlp05.dzn`, are plain text. The large ones, `wlp06` to `wlp20`, are compressed with gzip: decompress one before using it, for example `gunzip -k instances/wlp10.dzn.gz`.
- `docs/instance-ms-cflp-ci.md`: format of an instance.
- `docs/solution-ms-cflp-ci.md`: format of a solution.
- `docs/p05-assignment.pdf`: statement, in Spanish.
- `docs/p05-report.pdf`: report, in Spanish.

## Problem description

The **Multi-Source Capacitated Facility Location Problem with Customer Incompatibilities** (MS-CFLP-CI) is a variant of the classic facility location problem. In this scenario, we must decide which warehouses to open and how to assign stores to satisfy their demand at the lowest possible cost. This model introduces two key features:

1. Multi-source: Each store can receive their goods in multiple open warehouses simultaneously to complete their total demand.

2. Incompatibilities: There are pairs of stores that cannot be served by the same warehouse.

The objective of the MS-CFLP-CI is to minimize the sum of the fixed costs of opening warehouses and the variable transportation costs.

## Algorithms

- Greedy.
- GRASP: construction, then local search with the movements shift, swap stores, swap warehouses and ban incompatibility.
- GVNS: shaking, then local search with VND, RVND or RL.

## Build

Requires CMake and a C++ compiler. From this folder:

```shell
cmake -S . -B build
cmake --build build
```

## Run

From the `instances/` folder:

```shell
../build/MS-CFLP-CI-solver wlp01.dzn --greedy
../build/MS-CFLP-CI-solver wlp01.dzn --grasp --swap-s
../build/MS-CFLP-CI-solver wlp01.dzn --gvns --vnd
../build/MS-CFLP-CI-solver --help
```
