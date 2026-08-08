import pandas as pd
import matplotlib.pyplot as plt

# Leer el archivo benchmark
datos = pd.read_csv("benchmark.csv")

# ==========================
# Gráfica 1 - Tiempo
# ==========================
plt.figure(figsize=(8,5))
plt.plot(datos["Hilos"], datos["Tiempo(ms)"], marker='o', linewidth=2)
plt.title("Tiempo de ejecución")
plt.xlabel("Número de hilos")
plt.ylabel("Tiempo (ms)")
plt.grid(True)
plt.savefig("Tiempo.png")
plt.close()

# ==========================
# Gráfica 2 - SpeedUp
# ==========================
plt.figure(figsize=(8,5))
plt.plot(datos["Hilos"], datos["SpeedUp"], marker='o', linewidth=2)
plt.title("SpeedUp")
plt.xlabel("Número de hilos")
plt.ylabel("SpeedUp")
plt.grid(True)
plt.savefig("SpeedUp.png")
plt.close()

# ==========================
# Gráfica 3 - Eficiencia
# ==========================
plt.figure(figsize=(8,5))
plt.plot(datos["Hilos"], datos["Eficiencia"], marker='o', linewidth=2)
plt.title("Eficiencia")
plt.xlabel("Número de hilos")
plt.ylabel("Eficiencia (%)")
plt.grid(True)
plt.savefig("Eficiencia.png")
plt.close()

print("Gráficas generadas correctamente.")