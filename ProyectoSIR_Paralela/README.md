# Simulación del Modelo SIR en C++ con OpenMP

## Proyecto de Programación Paralela

**Estudiante:** Yendry Gomez  
**Matrícula:** 2021-0992  

---

# 1. Descripción del proyecto

Este proyecto consiste en la implementación de una simulación epidemiológica basada en el modelo SIR sobre una grilla bidimensional.

La población es representada mediante una matriz de celdas, donde cada celda representa una persona. Cada individuo puede encontrarse en diferentes estados epidemiológicos:

- Susceptible
- Infectado
- Recuperado
- Muerto

La simulación avanza día por día y aplica probabilidades de contagio, recuperación y muerte.

El proyecto fue desarrollado en dos versiones:

1. Implementación secuencial.
2. Implementación paralela utilizando OpenMP.

El objetivo principal es comparar el comportamiento y el rendimiento de ambas implementaciones.

---

# 2. Objetivos

## Objetivo general

Desarrollar una simulación del modelo SIR en C++ y comparar una implementación secuencial con una implementación paralela utilizando OpenMP.

## Objetivos específicos

- Implementar el modelo epidemiológico SIR.
- Representar la población mediante una grilla bidimensional.
- Implementar la versión secuencial.
- Implementar la versión paralela utilizando OpenMP.
- Dividir la grilla en bloques para distribuir el trabajo.
- Utilizar múltiples hilos de ejecución.
- Calcular estadísticas de la población.
- Exportar resultados a archivos CSV.
- Realizar experimentos de rendimiento con 1, 2, 4 y 8 hilos.
- Calcular SpeedUp y eficiencia.
- Generar gráficas de rendimiento.
- Crear una animación comparando las versiones secuencial y paralela.

---

# 3. Modelo SIR

El modelo SIR es un modelo matemático utilizado para representar la propagación de una enfermedad infecciosa.

En este proyecto se utilizan cuatro estados:

### Susceptible

Representa a una persona que todavía no ha sido infectada y puede contagiarse.

### Infectado

Representa a una persona que actualmente tiene la enfermedad y puede transmitirla a personas susceptibles cercanas.

### Recuperado

Representa a una persona que ya superó la infección.

### Muerto

Representa a una persona que falleció como consecuencia del proceso de la enfermedad.

---

# 4. Parámetros de la simulación

La simulación utiliza probabilidades para determinar la evolución de cada individuo.

Los parámetros principales utilizados son:

```text
Probabilidad de contagio:       0.30
Probabilidad de recuperación:   0.10
Probabilidad de muerte:         0.01