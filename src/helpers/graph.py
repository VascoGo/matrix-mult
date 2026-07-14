import pandas as pd
import matplotlib.pyplot as plt

# Updated names to include the new column
# Adjust 'GFlops' if your column header in the CSV is named differently
df = pd.read_csv('../../doc/blockresult.csv', names=['MatrixSize', 'BlockSize', 'Time', 'GFlops'])

# Create a figure with two subplots (1 row, 2 columns)
fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(16, 6))

for size in df['MatrixSize'].unique():
    subset = df[df['MatrixSize'] == size]
    
    # Plot 1: Execution Time (Existing logic)
    ax1.plot(subset['BlockSize'], subset['Time'], marker='o', label=f'Size {size}')
    
    # Plot 2: GFLOPS/s (New logic)
    ax2.plot(subset['BlockSize'], subset['GFlops'], marker='s', linestyle='--', label=f'Size {size}')

# Formatting the Time plot
ax1.set_xlabel('Block Size')
ax1.set_ylabel('Execution Time (seconds)')
ax1.set_title('Block Size vs. Execution Time')
ax1.legend()
ax1.grid(True)

# Formatting the GFLOPS plot
ax2.set_xlabel('Block Size')
ax2.set_ylabel('GFLOPS/s')
ax2.set_title('Block Size vs. Throughput (GFLOPS/s)')
ax2.legend()
ax2.grid(True)

plt.tight_layout()
plt.savefig('../../doc/graphs/performance_comparison.png')
plt.show()