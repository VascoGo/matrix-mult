import matplotlib.pyplot as plt

sizes = range(1024, 3584, 512)


time_basic = [94.127218825, 460.829174207, 788.784523056, 1798.62351901, 3587.281215649]
time_line = [96.804691009, 344.29008246, 846.102599306, 1663.552076262, 2879.895005249]

gflops_basic = [(2 * (n**3)) / t / 1e9 for n, t in zip(sizes, time_basic)]
gflops_line = [(2 * (n**3)) / t / 1e9 for n, t in zip(sizes, time_line)]

plt.figure(figsize=(10, 6))

plt.plot(sizes, gflops_basic, marker='o', label='Basic Multiplication')
plt.plot(sizes, gflops_line, marker='s', label='Line Multiplication')

plt.xlabel('Matrix Size')
plt.ylabel('Performance (GFlop/s)')
plt.title('Python Matrix Multiplication: Basic vs Line Performance')

plt.legend()
plt.grid(True)
plt.xticks(sizes)

plt.savefig('python_performance_graph.png')