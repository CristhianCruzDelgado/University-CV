# Documentation of class SolutionMDP

### Description

The `class SolutionMDP` represents all of the components of the **Maximum Diversity Problem**. It encapsulates a complete problem solution, storing all solution data generated from a subset of nodes as a solution for the problem.

The goal of the MDP is to maximize the distance between nodes.

| Attribute            | Type                   | Description                                                                                  |
|----------------------|------------------------|----------------------------------------------------------------------------------------------|
| instance_data_       | const InstanceMDP*     | Pointer to the problem instance containing all instance data                                 |
| subset_              | const std::vector<int> | The subset vector which contains the node id of the nodes that belong to the subset solution |
| time_                | double                 | Execution time required to compute the solution                                              |

### Results

> Table 1: Algorithm solutions

| filename           | n  | K  | m  | z    | S    | CPU time (ms) |
|--------------------|----|----|----|------|------|---------------|
| ...                | .. | .. | .. | ...  | ...  | ...           |
