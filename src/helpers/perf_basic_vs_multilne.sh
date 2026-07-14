#!/bin/bash

# Output CSV
OUTFILE="perf_results.csv"

# Header
echo "algorithm,matrix_size,event,value" > $OUTFILE

# Eventos disponíveis no teu sistema
EVENTS="L1-dcache-load-misses,L1-dcache-loads,LLC-load-misses,cycles,instructions"

# Tamanhos
LINE_SIZES=(1024 1536 2048 2560 3072 4096 6144 8192 10240)
BASIC_SIZES=(1024 1536 2048 2560 3072)

# Executáveis
LINE_EXE="../line_mult"
BASIC_EXE="../basic_mult"

# ---------------------------
# Line Multiplication
# ---------------------------
echo "Running Line Multiplication..."
for n in "${LINE_SIZES[@]}"; do
    echo "Running line n=$n..."

    perf stat -x , -e $EVENTS $LINE_EXE $n 2> temp_perf.txt

    awk -v alg="line" -v size="$n" -F, 'NF > 1 {print alg "," size "," $3 "," $1}' temp_perf.txt >> $OUTFILE
done

# ---------------------------
# Basic Multiplication
# ---------------------------
echo "Running Basic Multiplication..."
for n in "${BASIC_SIZES[@]}"; do
    echo "Running basic n=$n..."

    perf stat -x , -e $EVENTS $BASIC_EXE $n 2> temp_perf.txt

    awk -v alg="basic" -v size="$n" -F, 'NF > 1 {print alg "," size "," $3 "," $1}' temp_perf.txt >> $OUTFILE
done

# Cleanup
rm temp_perf.txt

echo "Done! Results saved to $OUTFILE"