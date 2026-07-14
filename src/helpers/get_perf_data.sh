#!/bin/bash

# Define the sizes and block sizes from your study
SIZES=(4096 6144 8192 10240)
BLOCKS=(128 256 512 1024)

# Header for your output file
echo "matrix_size,block_size,event,value" > results.csv

for s in "${SIZES[@]}"; do
    for b in "${BLOCKS[@]}"; do
        echo "Running: Size $s, Block $b"
        
        perf stat -x , -e cpu_core/cycles/,cpu_core/instructions/,cpu_core/L1-dcache-load-misses/,cpu_core/l2_rqsts.miss/,cpu_core/LLC-load-misses/ \
        ./a.out $s $b 2> temp_perf.txt

        awk -v s="$s" -v b="$b" -F, 'NF > 1 {print s "," b "," $3 "," $1}' temp_perf.txt >> results.csv
    done
done

rm temp_perf.txt
echo "Done! Results saved to results.csv"