from PIL import Image, ImageDraw, ImageFont
import os
import imageio.v2 as imageio

# ==========================================
# CARPETAS
# ==========================================

carpeta_secuencial = "../FINAL/FramesPNG"
carpeta_paralela = "../ProyectoSIR_Paralela/FramesPNG"

salida = "Animacion"

os.makedirs(salida, exist_ok=True)

# ==========================================
# ARCHIVOS
# ==========================================

frames_secuencial = sorted(
    [
        f for f in os.listdir(carpeta_secuencial)
        if f.endswith(".png")
    ],
    key=lambda x: int(
        x.replace("frame_", "").replace(".png", "")
    )
)

frames_paralela = sorted(
    [
        f for f in os.listdir(carpeta_paralela)
        if f.endswith(".png")
    ],
    key=lambda x: int(
        x.replace("frame_", "").replace(".png", "")
    )
)

cantidad = min(
    len(frames_secuencial),
    len(frames_paralela)
)

print("Frames secuenciales:", len(frames_secuencial))
print("Frames paralelos:", len(frames_paralela))
print("Frames utilizados:", cantidad)

# ==========================================
# CREAR GIF
# ==========================================

frames_gif = []

for i in range(cantidad):

    archivo_sec = os.path.join(
        carpeta_secuencial,
        frames_secuencial[i]
    )

    archivo_par = os.path.join(
        carpeta_paralela,
        frames_paralela[i]
    )

    imagen_sec = Image.open(archivo_sec).convert("RGB")
    imagen_par = Image.open(archivo_par).convert("RGB")

    # Tamaño uniforme
    ancho = 500
    alto = 500

    imagen_sec = imagen_sec.resize((ancho, alto))
    imagen_par = imagen_par.resize((ancho, alto))

    # Imagen final side-by-side
    lienzo = Image.new(
        "RGB",
        (ancho * 2, alto + 80),
        "white"
    )

    lienzo.paste(
        imagen_sec,
        (0, 80)
    )

    lienzo.paste(
        imagen_par,
        (ancho, 80)
    )

    dibujo = ImageDraw.Draw(lienzo)

    # Títulos
    dibujo.text(
        (ancho // 2 - 70, 25),
        "SECUENCIAL",
        fill="black"
    )

    dibujo.text(
        (ancho + ancho // 2 - 60, 25),
        "PARALELO",
        fill="black"
    )

    # Día
    dia = i + 1

    dibujo.text(
        (ancho - 45, 55),
        f"DIA {dia}",
        fill="black"
    )

    frames_gif.append(lienzo)

    print(f"Frame {dia}/{cantidad}")

# ==========================================
# GUARDAR GIF
# ==========================================

archivo_gif = os.path.join(
    salida,
    "SIR_Comparacion_Secuencial_vs_Paralelo.gif"
)

imageio.mimsave(
    archivo_gif,
    frames_gif,
    duration=0.10,
    loop=0
)

print()
print("======================================")
print("ANIMACION CREADA CORRECTAMENTE")
print("======================================")
print("Archivo:")
print(archivo_gif)