# Documentation of class InstanceMDP

### Description

The `class InstanceMDP` represents all of the components of the **Maximum Diversity Problem**. It encapsulates a complete problem instance, storing all instance data required to model the distances between nodes.

### Attributes

| Attribute             | Type                         | Description                                                                          |
|-----------------------|------------------------------|--------------------------------------------------------------------------------------|
| filename_             | const char*                  | The filename of the input data                                                       |
| n_                    | const int                    | The number of nodes                                                                  |
| k_                    | const int                    | The number of the dimension where the node is                                        |
| coordinates_          | const vector<vector<double>> | The coordinate matrix for each node                                                  |
| algorithm_            | const Algorithm*             | The algorithm which will solve the problem                                           |

### Strategy Pattern

The class implements the Strategy pattern through the Algorithm* pointer. The concrete solving algorithm is decoupled from the instance data: setAlgorithm(Algorithm*) injects any Algorithm implementation at runtime, and solve() delegates execution to it.
