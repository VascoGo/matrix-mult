import pandas as pd
import matplotlib.pyplot as plt

try:
    df = pd.read_csv('../../doc/csv/omp_results_line.csv')
except FileNotFoundError:
    print("File '../../doc/csv/omp_results_line.csv' not found")
    exit()

N = 8192
total_flops = 2 * (N ** 3) 

T1_SEQUENTIAL = df.loc[df['Threads'] == 1, 'BaseTime'].values

df['GFlops_Base'] = (total_flops / df['BaseTime']) / 1e9
df['GFlops_Collapse'] = (total_flops / df['CollapseTime']) / 1e9
df['GFlops_SIMD'] = (total_flops / df['SIMDTime']) / 1e9

df['Speedup_Base'] = T1_SEQUENTIAL / df['BaseTime']
df['Speedup_Collapse'] = T1_SEQUENTIAL / df['CollapseTime']
df['Speedup_SIMD'] = T1_SEQUENTIAL / df['SIMDTime']

# ==========================================
# GRAPH 1: Performance in GFlop/s
# ==========================================
plt.figure(figsize=(10, 6))

plt.plot(df['Threads'], df['GFlops_Base'], marker='o', label='Base (parallel for)')
plt.plot(df['Threads'], df['GFlops_Collapse'], marker='s', label='Collapse(2)')
plt.plot(df['Threads'], df['GFlops_SIMD'], marker='^', label='SIMD')

plt.xlabel('Number of Threads')
plt.ylabel('Performance (GFlop/s)')
plt.title('Line Multiplication (OpenMP): GFlop/s vs Threads (8192x8192)')
plt.xticks(df['Threads'])
plt.legend()
plt.grid(True)

plt.savefig('../../doc/graphs/omp_gflops_graph.png')
plt.close()

# ==========================================
# GRAPH 2: Speedup
# ==========================================
plt.figure(figsize=(10, 6))

plt.plot(df['Threads'], df['Speedup_Base'], marker='o', label='Base (parallel for)')
plt.plot(df['Threads'], df['Speedup_Collapse'], marker='s', label='Collapse(2)')
plt.plot(df['Threads'], df['Speedup_SIMD'], marker='^', label='SIMD')

plt.xlabel('Number of Threads')
plt.ylabel('Speedup (T1 / Tp)')
plt.title('Line Multiplication (OpenMP): Speedup vs Threads (8192x8192)')
plt.xticks(df['Threads'])
plt.legend()
plt.grid(True)

plt.savefig('../../doc/graphs/omp_speedup_graph.png')