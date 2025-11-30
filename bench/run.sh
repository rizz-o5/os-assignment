#!/bin/bash

sizes=("5" "10" "500" "2000" "5000")

for s in "${sizes[@]}"; do
    echo "=== SIZE $s x $s ===" | tee -a bench_results.txt

    ./../bin/mm_seq $s $s | tee -a bench_results.txt
    OMP_NUM_THREADS=4 ./../bin/mm_openmp $s $s | tee -a bench_results.txt
    ./../bin/mm_pthreads $s $s 4 | tee -a bench_results.txt
    mpirun --oversubscribe  -np 4 ./../bin/mm_mpi $s $s | tee -a bench_results.txt
done

