#!/bin/bash
#SBATCH --job-name=msort_bench
#SBATCH --output=slurm-%j.out
#SBATCH --error=slurm-%j.err
#SBATCH --time=00:20:00
#SBATCH --cpus-per-task=8
#SBATCH --mem=4G

module load gcc

make
chmod +x run_bench.sh
./run_bench.sh