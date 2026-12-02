# Documentation of class SolutionMSCFLPCI

### Description

The `class SolutionMSCFLPCI` represents all of the components of the **Multi-Supplier Capacitated Facility Location Problem with Client Incompatibilities (MS-CFLP-CI)**. It encapsulates a complete problem solution, storing all output data generated to deciding which warehouses to open and how each store is assigned to them

The goal of the MS-CFLP-CI is to minimize the total cost, which includes both the fixed costs of opening warehouses and supply costs between warehouses and clients. At the same time, the goods of every store must be fully satisfied, and all incompatibility constraints between clients must be respected

| Attribute            | Type                  | Description                                                                                   |
|----------------------|-----------------------|-----------------------------------------------------------------------------------------------|
| instance_data_       | InstanceMS_CFLP_CI*   | Pointer to the problem instance containing all input data                                     |
| warehouses_assigned_ | vector<short>         | Indices of warehouses selected to be open in the solution                                     |
| assignments_         | vector<vector<short>> | Matrix where assignments_[i][j] = x exist if store i is assigned to warehouse j               |
| good_supplied_       | vector<vector<float>> | Matrix where good_supplied_[i][j] is the fraction of goods of store i supplied by warehouse j |
| residual_capacity_   | vector<short>         | Remaining capacity of each warehouse after assigning goods                                    |
| residual_goods_      | vector<short>         | Remaining unsatisfied demand of each store                                                    |
| time_                | double                | Execution time required to compute the solution                                               |
| fixed_costs_sum_     | float                 | Total fixed cost of all opened warehouses                                                     |
| supply_costs_sum_    | float                 | Total transportation cost for supplying goods to stores                                       |
| objective_value_     | float                 | Total objective value (fixed costs plus supply costs)                                         |

### Solution description

Following the assignment statement ...

| Field           | Type              | Description |
|-----------------|-------------------|-------------|
| **Estructuras primarias** |||
| open            | boolean[m]        | open[j] = true if facility j is open (yj = 1) |
| x               | double[n][m]      | x[i][j]: fraction of demand di served by j (xij) |
| w               | boolean[n][m]     | w[i][j] = true if customer i is served by j (wij) |
| **Estructuras auxiliares** |||
| residualCap     | double[m]         | Capacidad libre de j: sj − Σᵢ∈I di · xij |
| clientsOf       | List[m]           | Clientes servidos (parcial o totalmente) por j |
| facilitiesOf    | List[n]           | Instalaciones que sirven al cliente i |
| incompCount     | int[n][m]         | Number of customers incompatible with i assigned to j |
| **Coste descompuesto** |||
| fixedCost       | double            | Σⱼ∈J fj · yj |
| transportCost   | double            | Σᵢ∈I Σⱼ∈J cij · di · xij |
| totalCost       | double            | fixedCost + transportCost |

### Resultados

Although several tables represent the solution, this is the one that measures the final objective value. It is used to compare the quality of the solutions produced by the different algorithms.

Table 9: Results
| Instancia | m     | n     | Greedy (value, time) |
|-----------|-------|-------|----------------------|
| wlp01     | 50    | 115   |    37004, ~0.0025    |
| wlp02     | 100   | 253   |    70313, ~0.03      |        
| wlp03     | 150   | 345   |    86477, ~0.07      |
| wlp04     | 200   | 479   |   103105, ~0.15      |
| wlp05     | 250   | 601   |   129380, ~0.4       |
| wlp06     | 300   | 705   |   151083, ~0.8       | 
| wlp07     | 400   | 1012  |   213769, ~2.5       | 
| wlp08     | 500   | 1277  |   248919, ~4.8       | 
| wlp09     | 600   | 1483  |    
| wlp10     | 700   | 1733  |    
| wlp11     | 800   | 2020  |    
| wlp12     | 900   | 2159  |    
| wlp13     | 1000  | 2305  |    
| wlp14     | 1200  | 2927  |    
| wlp15     | 1400  | 3445  |    
| wlp16     | 1600  | 4067  |    
| wlp17     | 1800  | 4373  |    
| wlp18     | 2000  | 4908  |    
| wlp19     | 2500  | 5882  |    
| wlp20     | 3000  | 7800  |    

### Solution representation

> Table 4: Facility solution

| ID | Estados | Costo fijo (fj) |
|----|---------|-----------------|
| .. | ...     | ...             |

> Table 5: Customer assignment information

| ID | ID | Demanda (di) | % |
|----|----|--------------|---|
| .. | .. | ...          | . |

> Table 6.1: Constraint check

| ID | Carga total      | Capacidad (sj)   | Estado   |
|----|------------------|------------------|----------|
| .. | ...              | ...              | ...      |

> Table 6.2: Incompatibility check

| Cliente primero  | Cliente segundo  | Estado   |
|------------------|------------------|----------|
| ...              | ...              | ...      |

> Table 7: Customer assignment solution

| ID | ID | Demanda (di * %) | Capacidad (sj)   | Subtotal |
|----|----|------------------|------------------|----------|
| .. | .. | ...              | ...              | ...      |

> Table 8: Objective values

| Objective values      | Cost        |
|-----------------------|-------------|
| Costo fijo (Tf)       | ...         |
| Costo transporte (Tt) | ...         |
| Total (T)             | T = Tf + Tt |
| Time (seconds)        | ...         |

> Table 9: Results according to the assignment

|----------------|---------------------|---------------------|----------------|
| wlp 1 .. 20    | clientes **m**      | instalaciones **n** | resultados ... |

> Table 10: Results according to the report

|----------------|------------------------|--------------------|--------------------|--------------------|--------------------|--------------------|
| wlp 1 .. 20    | instalaciones abiertas | costo fijo         | costo transporte   | costo total        | incompatibilidades | tiempo CPU         |
