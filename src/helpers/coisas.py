import pandas as pd
import matplotlib.pyplot as plt

# 1. Load the data
# Expected columns: matrix_size, block_size, event, value
df = pd.read_csv('results.csv')

# 2. Pivot the data so each 'event' becomes a column
df_pivot = df.pivot_table(index=['matrix_size', 'block_size'], 
                          columns='event', 
                          values='value').reset_index()

# Clean up column names (remove 'cpu_core/' prefix)
df_pivot.columns = [c.replace('cpu_core/', '').replace('/', '').strip() for c in df_pivot.columns]

# 3. Calculate Normalized Metrics
df_pivot['IPC'] = df_pivot['instructions'] / df_pivot['cycles']
df_pivot['L1_MPKI'] = (df_pivot['L1-dcache-load-misses'] / df_pivot['instructions']) * 1000
df_pivot['L2_MPKI'] = (df_pivot['l2_rqsts.miss'] / df_pivot['instructions']) * 1000
df_pivot['LLC_MPKI'] = (df_pivot['LLC-load-misses'] / df_pivot['instructions']) * 1000

# 4. Create the Visualization
fig, axes = plt.subplots(2, 2, figsize=(14, 10))
plt.subplots_adjust(hspace=0.4)

metrics = [
    ('IPC', 'Instructions Per Cycle (Higher is Better)'),
    ('L1_MPKI', 'L1 Misses per 1k Insns (Lower is Better)'),
    ('L2_MPKI', 'L2 Misses per 1k Insns (Lower is Better)'),
    ('LLC_MPKI', 'LLC Misses per 1k Insns (Lower is Better)')
]

for i, (col, title) in enumerate(metrics):
    ax = axes[i//2, i%2]
    for size in df_pivot['matrix_size'].unique():
        subset = df_pivot[df_pivot['matrix_size'] == size]
        ax.plot(subset['block_size'], subset[col], marker='o', label=f'N={size}')
    
    ax.set_title(title)
    ax.set_xlabel('Block Size')
    ax.set_ylabel('Value')
    ax.legend()
    ax.grid(True, linestyle='--', alpha=0.7)

plt.tight_layout()
plt.show()