#include <iostream>
#include <chrono>
#include "Simulation.h"

using namespace std;
using namespace std::chrono;

int main()
{
    const int FILAS = 100;
    const int COLUMNAS = 100;
    const int DIAS = 100;

    auto inicio = high_resolution_clock::now();

    Simulation simulacion(FILAS, COLUMNAS, DIAS);

    simulacion.inicializar();

    simulacion.simular();

    auto fin = high_resolution_clock::now();

    auto tiempo = duration_cast<milliseconds>(fin - inicio);

    cout << endl;
    cout << "==============================" << endl;
    cout << "Tiempo total: " << tiempo.count() << " ms" << endl;
    cout << "==============================" << endl;

    return 0;
}