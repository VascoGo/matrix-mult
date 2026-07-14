
The main objective of this assignment was to evaluate the performance of different algorithms regarding their single threaded performance and when using more than one thread to  to solve the problem of **matrix multiplication**. 

# Part 1 - Single Thread

The most **basic aproach** to the problem is the consists of iterating through each element of the *soon to be* resulting matrix and fully compute the value for that cell from the 2 given matrixes.

A better solution to improve on cache usage and therefore the performance in general is the **line algorithm** that consists in using *for loops* to select an element in the first matrix and computing part of the value for all the elements in the result that involve that same cell

The next step, to control the length of the line iterated in the *line algorithm* there's the **block algorithm** that divides the matrixes into blocks of a fixed size and used the *line algorithm* in each block, this makes it so that the perfect block size will neither overflow nor underuse the available cache in L1 and L2.

## Gflop/s Comparisons

![Comparison between Basic and Line algorithm](doc/graphs/gflops_line_vs_basic.png)

This graph showes the comparison in **Giga Floating point operations** per **second** from the first two algorithms. It is noticable the increase in *Gflop/s* for the line algorithm because of the abbility to store part of the line in cache (specially for smaller lenghts when cache can be stored in L1 or L2) and for that part the program does not need to access the main memory. In contrast, the *basic algorithm*, since it has to use a different line value for each computation it has to access the main memory for all iterations and therefore loses on the **operations per second** because of the time accessing the main memory.

![Comparison between 4 algorithms in Gflop/s in singlethread](doc/graphs/gflops_cpp_st.png)

Finally, the first two aproaches to solve the problem perish in comparison with the *block algorithm* because it doesn't only fetch data to the cache to prevent cache misses but it also reuses data before it leaves the cache because of the small block sizes.
-> This means that for the ideal block size it almost does not need the main memory because data doesn't leave the cache in the first place.

## Performance comparisons (perf)

![Performance comparison for basic vs line](doc/graphs/singlethread_line_vs_basic.png)

As commented before, the performance regarding cache hits and therefore *instructions per cycle (IPC)* is much higher for the *line algorithm* that fetches portions of data from lines of the matrix so to avoid misses when computing the next element.

![Performance comparison for basic vs line](doc/graphs/perf_block_vs_line_vs_basic.png)

Here is verifiable the high performance of the *block algorithm* even for big matrix sizes regarding cache misses and instructions per cycle, it's performance only may decrease for above optimal block sizes.

## Python Implementation Comparison (Other Language)

To further study the memory hierarchy's effect on performance, we implemented the basic and line algorithms in a second programming language, **Python**. We measured the execution time for matrices ranging from 1024x1024 to 3072x3072 with increments of 512.

![Performance comparison for basic vs line in Python](doc/graphs/python_performance_graph.png)

Although Python is slower than C++, the graph above illustrates that the memory access pattern is completely related to performance. The **Line Algorithm** manages to maintain a stable performance (around 0.020 GFlop/s) as the matrix size increases. However, the **Basic Algorithm** performance degrades for larger matrices, not considering the outlier point.
To understand why this happens, we measured relevant processor counters using the `perf` tool:

 - **Cache Misses**: The basic version suffered about 236.3 billion L1 data cache misses and about 463.7 billion L2 misses. In contrast, the line version reduced these numbers to about 35.9 billion (L1) and about 62.7 billion (L2). The basic algorithm jumps across memory addresses by iterating through columns, meaning that it doesn't take advantage of spatial proximity of the data in memory.
 - **Instructions Per Cycle (IPC)**: Because the line algorithm effectively uses the cache, the CPU avoids pipeline stalls. The `perf` data revealed that the basic version operated at only 3 instructions per cycle, while the line version achieved 5 instructions per cycle. Even though the line version executed more total instructions overall (125.5 trillion vs 90.2 trillion), it finished considerably faster for large matrices because the CPU didn't have to wait for data from the main memory.

**Note:** The raw data and outputs (all located in the "*doc*" directory) used for this section were:
 - python_on_mult_output.txt
 - python_on_mult_line_output.txt
 - perf_python_on_mult.csv
 - perf_python_on_mult_line.csv

# Part 2 - Performance evaluation of a multi-core implementation

## Point 1 - 4 Threads Basic Parallelization

One way to improve the performance of the **basic algorithm** is upgrading running it from a single thread to **4 threads**. There is more than one aproach to manage the parallelization on a problem, some that improve the performance substantially and others that may cause **dependency errors** and although the performance is better, the result may not be the expected.

![Comparisons for the normal matrix multiplication](doc/graphs/parallel_onmult.png)

First there is the **outer loop** variation where the parallelized for loop is the first. It is represented in the graph as the *green line* and it presents the best speed up and efficiency values out of the two tested variations.
-> Even though the number of threads is **4x**, the speed up goes beyond that limit because of **cache sharing** between the threads on L3 and also them having more available cache to possible later reusability.
-> Since there is only a single thread working in computing a single cell value, there is no chance for dependencies.

In alternative there is the **inner loop** variation where the one being parallelized is the one iterating over the lines and columns to do the actual computing. It is represented by the red slashed line and it presents dependecies.
-> There are 4 threads computing each cell value. That causes dependencies problems regarding the communication and synchronization between threads that turn out to read and write at the same time into the value accumulator for that cell
-> Also important to note that the parallelization is done foe each single cell there is a lot of forking and joining overhead and no good cache sharing benefits.

Finally there is the **Gflop/s** that benefits when the cache sharing is possible, that is, when the matrix size is small enough or the number of threads large enough for data to be available in cache. It is normal that for fixed threads count the GFlop/s value decreased over larger matrixes.

![Comparisons for the line matrix multiplication](doc/graphs/omp_base_line.png)

Here are the comparisons for the same strategies of **outter loop** and **inner loop** for the **line algorithm** while using only **4 threads** for the parallelization.
-> It is clear that the outter loop variation has a better performance because, like in base algorithm aproach, having threads working on different lines increases the amount of data going to cache and the sharing of it, at the same time, there is less overhead on forking processes and merging them
-> The inner loop variation has a massive overhead problem when forking, there will be **4x** the amount of cells in the matrix for processes, that is the main reason why it actually has a *negative* speedup so to say.

## Point 2 - Line Algorithm Scalability (8192x8192)

For this section, we focused on evaluating the scalability considering only Version 2 (the **Line Algorithm**). We executed the program for a fixed matrix size of 8192x8192 across varying thread counts: 1, 4, 8, 12, 16, 20, and 24 threads.

We explored three different OpenMP directives to parallelize the execution:
 - Base: Utilizing only `#pragma omp parallel for`.
 - Collapse: Utilizing `#pragma omp parallel for collapse(2)`.
 - SIMD: Utilizing `#pragma omp for simd` in the innermost loop.

### GFlop/s and Speedup Analysis
 
By plotting the graphs for GFlop/s and Speedup, we can take several conclusions regarding CPU architecture and memory bounds:

![OpenMP GFlop/s vs Threads](doc/graphs/omp_gflops_graph.png)

![OpenMP Speedup vs Threads](doc/graphs/omp_speedup_graph.png)

When running on a single thread, the SIMD directive outperformed the other versions. By using SIMD (Single Instruction, Multiple Data), the CPU utilizes vector registers to process multiple *double* values in a single clock cycle. Since only one thread was requesting data, the RAM could keep up with the data demand, allowing the CPU to run at full speed.

As we increased the number of threads from 4 up to 24, the speedup stopped growing. The Base version speedup curve flattens around 16 to 24 threads (stabilizing around 89 seconds). Three matrices of 8192x8192 *double* elements require over 1.5 GB of RAM. At a certain point, the memory bandwidth reaches its physical limit and cannot feed data to the 24 threads fast enough, causing the threads to stall regardless of how much compute power is available.

**Collapse(2)** performed the worst on higher thread counts. By fusing the first two loops, it created an iteration space of about 67 million tasks (8192 x 8192). Breaking the work into such small pieces forced OpenMP to spend too much time just managing the tasks (scheduling overhead), which ruined the sequential memory access that makes the Line Algorithm so fast.

While **SIMD** was the fastest on 1 thread, it became slower than the Base version with many threads. Since the RAM was already struggling to deliver data to everyone, forcing vectorization just added extra management work for the CPU without any real speed benefit.

### Conclusion
The `#pragma omp parallel for` **(Base)** was the most stable and efficient approach for running large matrices on many threads. It splits the work into large, continuous chunks of rows, keeping OpenMP's management overhead to an absolute minimum.

**Note:** The raw data and outputs (all located in the "*doc*" directory) used for this section were:
 - omp_results_line.csv