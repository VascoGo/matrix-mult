import matplotlib.pyplot as plt

# Tamanhos das matrizes
sizes = [1024, 1536, 2048, 2560, 3072]

# Tempos de execução em segundos
time_line = [9.15281, 19.1157, 54.9602, 102.171, 175.609, 456.352, 1757.38, 6882.9, 7951.51]
time_basic = [7.87941, 17.3943, 45.5911, 91.0249, 157.797, None, None, None, None]  # Não temos tempos para as matrizes maiores de basic

# Calcula GFlop/s, ignorando os valores None
gflops_line = [(2 * (n**3)) / t / 1e9 for n, t in zip(sizes, time_line)]
gflops_basic = [(2 * (n**3)) / t / 1e9 if t is not None else None for n, t in zip(sizes, time_basic)]

plt.figure(figsize=(12, 6))

# Gráfico Line Multiplication
plt.plot(sizes, gflops_line, marker='s', label='Line Multiplication')

# Gráfico Basic Multiplication (somente onde temos dados)
plt.plot([n for n, t in zip(sizes, gflops_basic) if t is not None],
         [t for t in gflops_basic if t is not None],
         marker='o', label='Basic Multiplication')

plt.xlabel('Matrix Size (n)')
plt.ylabel('Performance (GFlop/s)')
plt.title('Python Matrix Multiplication: Basic vs Line Performance')
plt.legend()
plt.grid(True)
plt.xticks(sizes, rotation=45)

# Guarda o gráfico
plt.savefig("../../doc/graphs/multline_vs_basic.png", dpi=300)
plt.show()