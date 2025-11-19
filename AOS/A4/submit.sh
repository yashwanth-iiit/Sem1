#!/bin/bash

##SBATCH --job-name=pyspark_deadlock_detection
##SBATCH --output=pyspark_deadlock_%j.out
##SBATCH --error=pyspark_deadlock_%j.err
##SBATCH --nodes=1
##SBATCH --ntasks-per-node=1
##SBATCH --cpus-per-task=4
##SBATCH --mem=4G

# Activate your virtual environment
source .venv/bin/activate

# Set variables for your script and input file
PYSPARK_SCRIPT="aos_assignment_4.py"
LOG_FILE="sample_hpc_rag.log"
NUM_CORES=${SLURM_CPUS_PER_TASK:-4}

echo "Running PySpark script with $NUM_CORES cores."

# Execute the PySpark job using spark-submit
spark-submit --master local[$NUM_CORES] $PYSPARK_SCRIPT $LOG_FILE $NUM_CORES

# Deactivate the virtual environment
deactivate
