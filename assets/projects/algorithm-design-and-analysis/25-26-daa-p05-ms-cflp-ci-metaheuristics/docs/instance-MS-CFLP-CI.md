# Documentation of class InstanceMSCFPLCI

### Description

The `class InstanceMSCFLPCI` represents all of the components of the **Multi-Supplier Capacitated Facility Location Problem with Client Incompatibilities (MS-CFLP-CI)**. It encapsulates a complete problem instance, storing all input data required to model warehouses, stores, supply costs, and pairwise store incompatibilities.

### Attributes

| Attribute            | Type                  | Description                                                                       |
|----------------------|-----------------------|-----------------------------------------------------------------------------------|
| capacity_            | vector<short>         | Capacity of each warehouse                                                        |
| fixed_cost_          | vector<short>         | Fixed opening cost of each warehouse                                              |
| goods_               | vector<short>         | Demand (goods required) of each store                                             |
| supply_cost_         | vector<vector<short>> | Matrix where supply_cost_[i][j] is the cost of supplying store j from warehouse i |
| incompatible_pairs_  | vector<ShortPair>     | List of store pairs ⟨i1, i2⟩ that cannot be assigned to the same warehouse        |

### Strategy Pattern

The class implements the Strategy pattern through the Algorithm* pointer. The concrete solving algorithm is decoupled from the instance data: setAlgorithm(Algorithm*) injects any Algorithm implementation at runtime, and solve() delegates execution to it. This allows switching between, for example, a greedy heuristic, a local search, or an exact solver without modifying this class.

### Instance description

Following the assignment statement ...

> "Customers (I): A set of n customers, where each customer i has a specific demand di."

The number of customers n is encoded as the number of rows of the `supply cost` matrix, and
the demand of each customer is stored in the `goods` vector, which also has size n.

> "Facilities (J): A set of m potential locations to open facilities, each with a fixed opening cost fj and a maximum supply capacity sj"

The number m of facility locations is encoded as the number of columns of the `supply cost` matrix,
the fixed opening cost is stored in the `fixed cost` vector and the maximum capacity in the `capacity` vector, both of size m.

> "Transport costs: A cost cij for each unit of demand sent from facility j to customer i."

The transport cost is stored in the `supply cost` matrix, so that each facility location has a transport cost to each customer.

> "Incompatibility constraints (C): A set of customer pairs ⟨i1, i2⟩ that can never be supplied by the same facility."

The constraints mean that two customers cannot be served by the same facility, so incompatible customers are stored in the `incompatible pairs` vector.

### Instance representation

> Table 1.1: Facility information
> Table 1.2: Customer information

| ID | Capacidad (sj) | Coste Fijo (fj) | 
|----|----------------|-----------------|
| .. | ...            | ...             |

| ID | Demanda (di) | Incompatibilidades |
|----|--------------|--------------------|
| .. | ...          | ...                |

> Table 2: Unit transport cost matrix (cij)

|                     | instalaciones 1 .. m |
|---------------------|----------------------|
| **clientes 1 .. n** | ...                  |
