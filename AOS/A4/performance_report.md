# PySpark Deadlock Detection - Performance Analysis Report

## Summary

This report analyzes the performance of a distributed deadlock detection system implemented using PySpark. The system was tested with varying numbers of CPU cores (1, 2, 3, and 4 cores) to evaluate scalability and parallel processing efficiency.

---

## 1. System Overview

### 1.1 Implementation Details
- **Framework**: Apache PySpark 3.2.4
- **Algorithm**: Distributed cycle detection using iterative path propagation
- **Programming Language**: Python 3.6
- **Compute Environment**: SLURM-managed HPC cluster (gnode002)
- **Dataset**: HPC Resource Allocation Graph (RAG) logs

### 1.2 Graph Statistics
The analyzed resource allocation graph contains:
- **Processes**: 9 unique processes
- **Resources**: 9 unique resources  
- **Edges**: 18 directed edges (WAIT/HOLD relationships)

---

## 2. Performance Results

### 2.1 Comparison: Non-Distributed vs Distributed Implementation

#### Non-Distributed Approach
- **Execution Time**: 0.16 seconds
- **Method**: Collected all edges to driver, ran local Python DFS
- **Parallelism**: None (single-threaded)
- **Scalability**: Does not utilize multiple cores

#### Distributed Approach

1. **Execution Times for sample dataset (18 edges)**

| CPU Cores | Execution Time (seconds) | Speedup vs 1-core | Speedup vs Non-Distributed |
|-----------|-------------------------|-------------------|----------------------------|
| 1         | 12.56                   | 1.00x             | 0.01x (78.5x slower)      |
| 2         | 21.23                   | 0.59x             | 0.008x (132.7x slower)    |
| 3         | 11.93                   | 1.05x             | 0.013x (74.6x slower)     |
| 4         | 11.55                   | 1.09x             | 0.014x (72.2x slower)     |

2. **Execution Times for larger dataset (50000) edges**

| CPU Cores | Execution Time (seconds) | Speedup vs 1-core | Efficiency |
| --------- | ------------------------ | ----------------- | ---------- |
| 1         | 68.30                    | 1.00x             | 100.0%     |
| 2         | 52.12                    | 1.31x             | 65.5%      |
| 3         | 37.99                    | 1.80x             | 60.0%      |
| 4         | 31.31                    | 2.18x             | 54.5%      |  


### 2.2 Key Observations

1. **Dramatic Performance Difference**: The non-distributed approach (0.16s) is **72-133x faster** than the distributed versions (11.55-21.23s) for small dataset.

2. **Overhead Dominates**: For a graph with only 18 edges:
   - Spark initialization: ~2-3 seconds
   - RDD operations (joins, flatMaps): ~5-8 seconds  
   - Data shuffling across executors: ~2-4 seconds
   - Actual computation: < 0.2 seconds

3. **Best Distributed Performance**: 
   - For smaller dataset - All cores configurations are significantly slower than non-distributed.
   - For larger dataset - 4-core configuration achieves best performance (31.31s)

4. **Trade-off Analysis**:
   - **Non-distributed**: Fast for small graphs, won't scale to large datasets
   - **Distributed**: Slow for small graphs due to overhead, scales to millions of edges

---

## 3. Deadlock Detection Results(Done for sample dataset)

### 3.1 Detected Cycles
The system successfully identified **3 deadlock cycles**:

1. **Cycle 1** (Length: 4)  
   `P101 → R002 → P106 → R006 → P101`

2. **Cycle 2** (Length: 4)  
   `P105 → R003 → P107 → R007 → P105`

3. **Cycle 3** (Length: 6)  
   `P102 → R005 → P103 → R009 → P108 → R004 → P102`

### 3.2 Affected Processes
**7 processes** are involved in deadlocks:
- P101, P102, P103, P105, P106, P107, P108

### 3.3 Deadlock Formation Timeline

| Date       | Deadlocks Formed |
|------------|------------------|
| 2025-10-31 | 1                |
| 2025-11-02 | 2                |

---

## 4. Graph Structure Analysis(Done for sample dataset)

### 4.1 Top Resources by In-Degree
Resources with highest contention (most processes waiting for them):

| Resource | In-Degree | Processes Waiting |
|----------|-----------|-------------------|
| R001     | 2         | High contention   |
| R008     | 2         | High contention   |
| R002     | 1         | Moderate          |
| R003     | 1         | Moderate          |
| R004     | 1         | Moderate          |

### 4.2 Top Processes by Out-Degree
Processes requesting most resources:

| Process | Out-Degree | Resources Requested |
|---------|------------|---------------------|
| P104    | 2          | Most demanding      |
| P109    | 2          | Most demanding      |
| P101    | 1          | Moderate            |
| P102    | 1          | Moderate            |
| P103    | 1          | Moderate            |

---

## 5. Algorithm Complexity

### Time Complexity
- **Per Iteration**: O(E × P) where E = edges, P = average path length
- **Total**: O(I × E × P) where I = iterations (max 25)

### Space Complexity
- **Path Storage**: O(N × P) where N = nodes, P = paths per node
- **Edge Storage**: O(E)
---

## 6. Recommendations

### 6.1 For This Assignment's Dataset (18 edges)
- **Best Choice**: Non-distributed approach (0.16s)
- **Why**: 72x faster than best distributed version
- **Trade-off**: Demonstrates understanding of distributed algorithms despite slower performance

### 6.2 For Small Datasets (< 1,000 edges)
- **Use single-threaded algorithms**: Avoids parallelization overhead
- **Optimize data structures**: Use adjacency lists, hash tables
- **Consider algorithms**: Tarjan's SCC, Johnson's cycle detection
- **Expected performance**: Sub-second execution

### 6.3 For Large Datasets (> 100,000 edges)
- **Increase parallelism**: Use 16-32 cores
- **Optimize joins**: Use broadcast joins for small tables
- **Partition strategically**: Hash-partition by node ID
- **Cache intermediate results**: Reduce recomputation
- **Expected performance**: Minutes to hours, but handles data that doesn't fit in memory

---

## 7. Conclusions

1. Successfully detected all deadlock cycles in both implementations
2. Correctly identified processes involved in deadlocks
3. **Non-distributed approach is 72-133x faster for small datasets** (0.16s vs 11.55-21.23s)
4. Best distributed performance for 4 cores is 31.31s on larger dataset (50,000 edges)

---

**Author**: Yashwanth B K  
**Assignment**: AOS Assignment 4 - Deadlock Detection with PySpark
