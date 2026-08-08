#pragma once

#include <fstream>

class Benchmark
{
public:

    Benchmark();

    void guardarResultado(
        int hilos,
        double tiempo,
        double speedup,
        double eficiencia);

    void cerrar();

private:

    std::ofstream archivo;
};
