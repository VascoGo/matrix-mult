# High-Performance Matrix Multiplication & Cache Analysis

An empirical study and implementation of various matrix multiplication algorithms designed to analyze the impact of CPU cache hierarchies, memory access patterns, and multi-core parallelization. This project includes single-threaded optimizations (Basic, Line, and Blocked matrix multiplication) in C++ and Python, along with multi-threaded parallelization using OpenMP.

To understand performance limitations, the algorithms were profiled using Linux `perf` to measure CPU instructions per cycle (IPC), L1/L2 cache misses, and execution bottlenecks.

> **Academic Context:** This project was developed in an academic environment at the Faculty of Engineering of the University of Porto (FEUP) for the **Parallel and Distributed Computing** (*Computação Paralela e Distribuída* - CPD) course. Co-developed in a team of 3 students. Developed by Vasco Gonçalves, Catarina Bastos, and Martim Neves.

---

## Tech Stack

* **Programming Languages:** C++ (GCC), Python 3
* **Parallel Computing Framework:** OpenMP
* **Profiling & Analysis Tools:** Linux `perf` (hardware performance counters)
* **Data Visualization:** Python (Matplotlib) / Gnuplot

---

## My Contributions & Key Features Developed

I co-designed the benchmarking framework and was specifically responsible for developing the cache-optimized algorithms and parallel workloads:

* **Blocked Matrix Multiplication:** Implemented the cache-blocked multiplication algorithm in C++, which groups computations into sub-matrices (blocks) to maximize temporal cache locality within the L1 and L2 CPU caches.
* **OpenMP Parallelization:** Designed and implemented multi-core versions of both the Basic and Line algorithms.
  * Evaluated parallelization strategies at different loop depths (outer vs. inner loop parallelization).
  * Resolved data dependencies and thread-race conditions on accumulation registers.
* **Performance Measurement & Profiling:** Conducted extensive hardware profiling using the Linux `perf` tool.
  * Measured hardware performance counters including L1 data cache loads/misses, L2 requests/misses, and Instructions Per Cycle (IPC) to explain performance deltas.
* **Data & Comparative Analysis:** Assisted in plotting execution time and GFlop/s graphs, drawing major architectural conclusions regarding CPU execution pipelines and memory bandwidth bottlenecks.

---

## Performance & Cache Optimization Conclusions

Based on our empirical analysis (detailed in the [Project Analysis](./Analysis.md) document):

### 1. Single-Threaded Caching and Spatial Locality
* **Line Algorithm vs. Basic Algorithm:** The Basic algorithm accesses memory column-wise, jumping across memory addresses and causing high L1/L2 cache misses. The Line algorithm reorganizes the loop to access memory sequentially (row-wise), drastically reducing L1 data cache misses (by ~85% in Python tests) and boosting Instructions Per Cycle (IPC) from 3 to 5.
* **Block Algorithm:** For large matrix sizes, the Block algorithm outperformed the Line algorithm by partition-size tuning. It reuses data before it leaves the CPU cache, avoiding main memory requests.

### 2. Multi-Core OpenMP Parallelization (4 Threads)
* **Outer Loop Parallelization:** Achieved high efficiency and near-linear (sometimes super-linear) speedups. Running threads on different rows increases the amount of data stored in the shared L3 cache, minimizing fork/join synchronization overhead.
* **Inner Loop Parallelization:** Suffered from extreme scheduling overhead (forking and joining threads for each cell) and synchronization bottlenecks on accumulator writes, resulting in negative speedup.

### 3. OpenMP Scalability (8192x8192 Matrix)
* **Memory Bandwidth Bottleneck:** When scaling the Line algorithm from 1 to 24 threads, speedup capped around 16–24 threads. Three matrices of size 8192x8192 (double-precision) occupy over 1.5 GB. At high thread counts, the RAM bandwidth reaches its physical limit, causing threads to stall waiting for data.
* **Directives Comparison:** 
  * The standard `#pragma omp parallel for` **(Base)** was the most stable and performant.
  * `collapse(2)` suffered from heavy scheduling overhead (managing ~67 million tasks), breaking sequential memory access.
  * `SIMD` (Single Instruction, Multiple Data) was fastest on 1 thread but added unnecessary register allocation overhead on higher thread counts under memory bottlenecks.

---

## Project Structure

Key paths in this repository:
* [src/matrixproduct.cpp](./src/matrixproduct.cpp) — Core C++ benchmarking code with interactive selection menu for single-threaded and OpenMP parallel runs.
* [src/mult.py](./src/mult.py) — Python script implementing Basic and Line algorithms for cross-language performance comparisons.
* [src/helpers/](./src/helpers) — Helper Python and shell scripts to automate data collection and plot performance graphs.
* [doc/](./doc) — Performance charts (GFlop/s vs. Matrix size, speedup graphs) and raw CSV data logs.

---

## Authors

* **Vasco Gonçalves** (up202305513) — Portfolio Author
* Catarina Bastos (up202307631)
* Martim Neves (up202307635)

---

## Getting Started

To learn how to compile, execute, benchmark, and profile the project using `perf`, please refer to our execution guide:
* **[View Installation & Execution Instructions](./INSTRUCTIONS.md)**
