import os
import numpy as np
import matplotlib.pyplot as plt
from matplotlib.colors import ListedColormap

carpeta = "Frames"
salida = "FramesPNG"

os.makedirs(salida, exist_ok=True)

cmap = ListedColormap([
    "green",
    "red",
    "blue",
    "black"
])

archivos = sorted(
    [f for f in os.listdir(carpeta) if f.endswith(".txt")],
    key=lambda x: int(
        x.replace("frame_", "").replace(".txt", "")
    )
)

for archivo in archivos:

    datos = np.loadtxt(
        os.path.join(carpeta, archivo),
        dtype=int
    )

    plt.figure(figsize=(6, 6))

    plt.imshow(
        datos,
        cmap=cmap,
        vmin=0,
        vmax=3
    )

    dia = archivo.replace("frame_", "").replace(".txt", "")

    plt.title("Simulación Secuencial - Día " + dia)

    plt.axis("off")

    nombre = archivo.replace(".txt", ".png")

    plt.savefig(
        os.path.join(salida, nombre),
        dpi=150,
        bbox_inches="tight"
    )

    plt.close()

print("Frames secuenciales generados correctamente.")