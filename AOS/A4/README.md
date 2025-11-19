# PySpark Deadlock Detection System

A distributed deadlock detection system implemented using Apache PySpark for analyzing Resource Allocation Graphs (RAG) in HPC environments.

## 📋 Overview

This project implements cycle detection in directed graphs to identify deadlocks in concurrent systems. It uses PySpark's distributed computing capabilities to process WAIT/HOLD relationships between processes and resources.

## 🚀 Features

- **Distributed Cycle Detection**: Iterative path propagation using Spark RDD operations
- **Graph Analysis**: Computes in-degree/out-degree metrics for processes and resources
- **Timeline Analysis**: Tracks deadlock formation over time
- **Scalable Design**: Handles large-scale graphs with thousands of nodes and edges

## 📊 Performance

| Implementation | Dataset Size | Execution Time | Best For |
|----------------|--------------|----------------|----------|
| Non-Distributed | 18 edges | 0.16s | Graphs < 1,000 edges |
| Distributed (4 cores) | 18 edges | 11.55s | Graphs > 100,000 edges |

**Key Insight**: Distributed processing adds overhead but enables scalability for large datasets that don't fit in memory.

## 🛠️ Requirements

- Python 3.6+
- PySpark 3.2.4+
- SLURM (for cluster execution)

## 📦 Installation

### On HPC Cluster (SLURM)

```bash
# Create virtual environment
python3 -m venv .venv --copies

# Activate environment
source .venv/bin/activate

# Install PySpark
pip install --upgrade pip
pip install --no-cache-dir pyspark

# Verify installation
python -c "import pyspark; print(pyspark.__version__)"
```

## 🎯 Usage

### Running on SLURM

```bash
# Submit job
sbatch submit.slurm

# Check job status
squeue -u $USER

# View results
cat pyspark_deadlock_<job_id>.out
```

### Running Locally (for small datasets)

```bash
source .venv/bin/activate
python aos_assignment_4.py sample_hpc_rag.log 4
```

### Command Line Arguments

```bash
python aos_assignment_4.py <log_file> <num_cores>
```

- `log_file`: Path to the RAG log file
- `num_cores`: Number of CPU cores to use

## 📝 Input Format

Log file format (tab or space-separated):
```
DATE       TIME     LEVEL  PROCESS  RESOURCE
2025-10-30 10:00:00 WAIT   P101     R001
2025-10-30 10:01:00 HOLD   R001     P102
```

## 📤 Output Format

```
<num_processes>
<num_resources>
<num_edges>
<execution_time>
<num_cycles>
<cycle_1_nodes>
<cycle_2_nodes>
...
<num_deadlocked_processes>
<deadlocked_processes>
<date> <count>
...
<top_resources_by_indegree>
<top_processes_by_outdegree>
```

### Example Output

```
9
9
18
11.55
3
P101 R002 P106 R006
P105 R003 P107 R007
P102 R005 P103 R009 P108 R004
7
P101 P102 P103 P105 P106 P107 P108
2025-10-31 1
2025-11-02 2
R001 2
R008 2
P104 2
P109 2
```

## 🔧 Configuration

### SLURM Script (`submit.slurm`)

```bash
#!/bin/bash
#SBATCH --job-name=pyspark_deadlock_detection
#SBATCH --output=pyspark_deadlock_%j.out
#SBATCH --error=pyspark_deadlock_%j.err
#SBATCH --nodes=1
#SBATCH --ntasks-per-node=1
#SBATCH --cpus-per-task=4
#SBATCH --mem=4G
#SBATCH --time=00:05:00

PYSPARK_SCRIPT="aos_assignment_4.py"
LOG_FILE="sample_hpc_rag.log"
NUM_CORES=$SLURM_CPUS_PER_TASK

export PYTHONPATH=/path/to/.venv/lib/python3.6/site-packages:$PYTHONPATH

python3 $PYSPARK_SCRIPT $LOG_FILE $NUM_CORES
```

## 📊 Performance Testing

Run performance tests with different core counts:

```bash
# Create test script
cat > run_performance_tests.sh << 'EOF'
#!/bin/bash
for cores in 1 2 4 8; do
    echo "Testing with $cores cores..."
    job_id=$(sbatch --cpus-per-task=$cores \
           --job-name=pyspark_${cores}core \
           --output=pyspark_${cores}core_%j.out \
           submit.slurm | awk '{print $4}')
    
    while squeue -j $job_id 2>/dev/null | grep -q $job_id; do
        sleep 5
    done
done
EOF

chmod +x run_performance_tests.sh
./run_performance_tests.sh
```

## 🧪 Algorithm Details

### Cycle Detection Algorithm

1. **Initialize**: Each node starts with a path containing only itself
2. **Iterate**: For each iteration (max 25):
   - Join paths with edges to extend them
   - Detect cycles when path returns to start node
   - Prune paths that contain loops (not cycles)
3. **Normalize**: Rotate cycles to start with minimum element
4. **Deduplicate**: Remove duplicate cycles
5. **Sort**: Order by length, then lexicographically

### Time Complexity
- Per iteration: O(E × P) where E = edges, P = avg path length
- Total: O(I × E × P) where I = iterations

### Space Complexity
- O(N × P) where N = nodes, P = paths per node

## 🐛 Troubleshooting

### Issue: ModuleNotFoundError: No module named 'pyspark'

**Solution:**
```bash
# Set PYTHONPATH in submit.slurm
export PYTHONPATH=/path/to/.venv/lib/python3.6/site-packages:$PYTHONPATH
```

### Issue: Out of memory during installation

**Solution:**
```bash
pip install --no-cache-dir pyspark
```

### Issue: Java gateway process exited

**Solution:**
- Increase memory: `#SBATCH --mem=8G`
- Run on compute node (not login node)

### Issue: QOSMaxSubmitJobPerUserLimit

**Solution:**
- Wait for existing jobs to complete
- Submit jobs sequentially with wait loops

## 📈 Results Summary

### Detected Deadlocks
- **Total Cycles**: 3
- **Affected Processes**: 7 out of 9
- **Formation Timeline**: 2 days (Oct 31 - Nov 2, 2025)

### Graph Metrics
- **Processes**: 9
- **Resources**: 9
- **Edges**: 18 (WAIT/HOLD relationships)

### Performance Comparison
- **Non-distributed**: 0.16s (best for small datasets)
- **Distributed (1 core)**: 12.56s
- **Distributed (4 cores)**: 11.55s (best distributed performance)

## 📚 Project Structure

```
.
├── aos_assignment_4.py          # Main PySpark application
├── submit.slurm                 # SLURM job script
├── run_performance_tests.sh     # Performance testing script
├── sample_hpc_rag.log          # Input log file
├── .venv/                      # Python virtual environment
├── README.md                   # This file
└── report.pdf                  # Performance analysis report
```

## 👥 Author

**CS3304.031**  
Advanced Operating Systems - Assignment 4

## 📄 License

Academic project - for educational purposes only.

## 🙏 Acknowledgments

- Apache Spark community
- SLURM workload manager
- Course instructors and TAs

---

**Last Updated**: November 5, 2025
