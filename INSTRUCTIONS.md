# Installation & Execution Instructions (Assignment 1)

This guide provides instructions on how to compile, execute, benchmark, and profile the matrix multiplication algorithms on your local machine.

---

## Prerequisites

To build and run the C++ and Python benchmarking suites, you need the following:
* **Operating System:** Linux is highly recommended, as the profiling tool (`perf`) is Linux-specific.
* **Compiler:** `g++` (GCC) with support for C++11 and OpenMP.
* **Python Runtime:** Python 3.x (with standard libraries).
* **Profiling Utility:** Linux `perf` utility (can be installed on Ubuntu/Debian via `sudo apt install linux-tools-common linux-tools-generic`).

---

## Project Structure

Key paths in this repository:
* [src/matrixproduct.cpp](file:///home/vasco/faculdade/3y-feup/CPD/g11/assign1/src/matrixproduct.cpp) — Core C++ algorithms and menu-driven benchmarking interface.
* [src/mult.py](file:///home/vasco/faculdade/3y-feup/CPD/g11/assign1/src/mult.py) — Python implementations for cross-language comparison.
* [src/helpers/](file:///home/vasco/faculdade/3y-feup/CPD/g11/assign1/src/helpers) — Automated test scripts and plotting programs.

---

## Building the Project

The C++ source file utilizes OpenMP directives. It should be compiled with optimization flags (`-O3`) to reflect realistic compiler optimization environments.

1. Navigate to the `src/` directory:
   ```bash
   cd src
   ```
2. Compile using `g++` with OpenMP and optimization enabled:
   ```bash
   g++ -O3 -fopenmp matrixproduct.cpp -o matrixproduct
   ```

To clean up the compiled binary:
```bash
rm -f matrixproduct
```

---

## Running the Benchmarks

> [!IMPORTANT]
> The C++ program writes output CSV files using relative paths (e.g., `../doc/csv/...`). To ensure files are saved in the correct directories without errors, **you must execute the compiled binary from inside the `src/` directory**.

### 1. Interactive Menu Mode
To run the interactive CLI interface to select specific benchmarking loops:
```bash
./matrixproduct
```
You will be prompted with the following menu:
* `1` — Single-threaded Basic multiplication (writes to `../doc/csv/mult_results.csv`)
* `2` — Single-threaded Line multiplication (writes to `../doc/csv/mult_line_results.csv`)
* `3` — Block multiplication benchmarking (writes to `../doc/blockresult.csv` for block sizes 128 to 1024)
* `4` — OpenMP Basic Multiplication (evaluates outer vs inner loops, writes to `../doc/csv/parallel_mult.csv`)
* `5` — OpenMP Line Multiplication scaling (evaluates threads count 1 to 24, writes to `../doc/csv/omp_results_line.csv`)
* `6` — OpenMP Line Base vs Base-2 Loop structures (writes to `../doc/csv/omp_results_base_line.csv`)

### 2. Standalone Program Mode
You can run individual benchmarks directly from the command line by passing dimensions and block sizes as arguments:

* **Basic Multiplication Standalone:**
  ```bash
  # Syntax: ./matrixproduct <matrix_size>
  ./matrixproduct 1024
  ```
* **Line Multiplication Standalone:**
  ```bash
  # Syntax: ./matrixproduct <matrix_size> <block_size>
  ./matrixproduct 2048 256
  ```

### 3. Running the Python Comparison
To run the Python implementations (Basic and Line algorithms):
```bash
# From the assign1 root folder
python3 src/mult.py
```

---

## CPU Cache & Hardware Profiling

To gather the performance statistics (cache misses, IPC, instructions) discussed in the project analysis, use the Linux `perf` utility. 

Run the C++ program under `perf stat` (ensure you have root privileges or `perf_event_paranoid` configured):

### Basic profiling (cycles, instructions, IPC, cache misses):
```bash
perf stat ./matrixproduct 2048
```

### Detailed Cache analysis (L1 and L2 cache loads/misses):
```bash
perf stat -e L1-dcache-loads,L1-dcache-load-misses,l2_rqsts.references,l2_rqsts.misses ./matrixproduct 2048 256
```
This command output will show you the exact number of L1 and L2 cache accesses alongside their miss ratios, demonstrating the cache locality differences between the Basic and Line layouts.
