import os
import numpy as np
import matplotlib.pyplot as plt
from matplotlib.colors import ListedColormap

# Carpeta donde están los txt
carpeta = "Frames"

# Carpeta donde se guardarán las imágenes
salida = "FramesPNG"

os.makedirs(salida, exist_ok=True)

# Colores:
# 0 = Susceptible (verde)
# 1 = Infectado (rojo)
# 2 = Recuperado (azul)
# 3 = Muerto (negro)

cmap = ListedColormap([
    "green",
    "red",
    "blue",
    "black"
])

archivos = sorted(
    [f for f in os.listdir(carpeta) if f.endswith(".txt")]
)

for archivo in archivos:

    datos = np.loadtxt(os.path.join(carpeta, archivo))

    plt.figure(figsize=(6,6))
    plt.imshow(datos, cmap=cmap, vmin=0, vmax=3)

    plt.title(archivo.replace(".txt",""))

    plt.axis("off")

    nombre = archivo.replace(".txt",".png")

    plt.savefig(
        os.path.join(salida, nombre),
        dpi=150,
        bbox_inches="tight"
    )

    plt.close()

print("Frames generados correctamente.")