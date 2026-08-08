#include "Benchmark.h"

Benchmark::Benchmark()
{
    archivo.open("benchmark.csv");

    archivo
        << "Hilos,"
        << "Tiempo(ms),"
        << "SpeedUp,"
        << "Eficiencia\n";
}

void Benchmark::guardarResultado(
    int hilos,
    double tiempo,
    double speedup,
    double eficiencia)
{
    archivo
        << hilos << ","
        << tiempo << ","
        << speedup << ","
        << eficiencia << "\n";
}

void Benchmark::cerrar()
{
    archivo.close();
}