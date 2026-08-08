#include <iostream>
#include <chrono>
#include <vector>
#include <fstream>
#include <omp.h>
#include "Simulation.h"
#include <string>
#include <iomanip>

using namespace std;
using namespace std::chrono;

int main()
{
    const int FILAS = 100;
    const int COLUMNAS = 100;
    const int DIAS = 100;

    vector<int> hilos = { 1, 2, 4, 8 };

    ofstream benchmark("Resultados\\benchmark.csv");

    benchmark << "Hilos,Tiempo(ms),SpeedUp,Eficiencia\n";

    double tiempoBase = 0;

    for (int numHilos : hilos)
    {
        double tiempo = 0;

        // Ejecutar 3 veces y sacar el promedio
        for (int prueba = 1; prueba <= 3; prueba++)
        {
            omp_set_num_threads(numHilos);

            cout << "\n==========================================" << endl;
            cout << "SIMULACION SIR - OPENMP" << endl;
            cout << "==========================================" << endl;
            cout << "Hilos configurados : " << numHilos << endl;
            cout << "Procesadores disponibles : "
                << omp_get_num_procs() << endl;
            cout << "Maximo de hilos OpenMP : "
                << omp_get_max_threads() << endl;
            cout << "==========================================" << endl;

            Simulation simulacion(FILAS, COLUMNAS, DIAS);

            string nombreCSV =
                "Resultados\\estadisticas_" +
                to_string(numHilos) +
                "_prueba_" +
                to_string(prueba) +
                ".csv";

            simulacion.crearCSV(nombreCSV);

            double inicio = omp_get_wtime();

            simulacion.inicializar();

            simulacion.simular();

            double fin = omp_get_wtime();

            tiempo += (fin - inicio) * 1000.0;
        }

        // Promedio
        tiempo /= 3.0;

        if (numHilos == 1)
            tiempoBase = tiempo;

        double speedup = 1.0;
        double eficiencia = 1.0;

        if (numHilos != 1)
        {
            speedup = tiempoBase / tiempo;
            eficiencia = speedup / numHilos;
        }

        benchmark
            << numHilos << ","
            << fixed
            << setprecision(2)
            << tiempo << ","
            << speedup << ","
            << eficiencia * 100
            << "\n";

        cout << "\n======================================" << endl;
        cout << "Hilos      : " << numHilos << endl;
        cout << "Tiempo Promedio : " << tiempo << " ms" << endl;
        cout << "SpeedUp    : " << speedup << endl;
        cout << "Eficiencia : " << eficiencia * 100 << "%" << endl;
        cout << "======================================" << endl;
    }

    benchmark.close();

    cout << "\n=========================================" << endl;
    cout << "Benchmark finalizado correctamente." << endl;
    cout << "Archivo generado: Resultados\\benchmark.csv" << endl;
    cout << "=========================================" << endl;


    cout << "\n===================================================" << endl;
    cout << "          RESUMEN DEL BENCHMARK" << endl;
    cout << "===================================================" << endl;
    cout << "Simulacion completada correctamente." << endl;
    cout << "Cantidad de configuraciones probadas : 4" << endl;
    cout << "Cantidad de pruebas por configuracion : 3" << endl;
    cout << "Archivos CSV generados correctamente." << endl;
    cout << "Benchmark almacenado en Resultados\\benchmark.csv" << endl;
    cout << "===================================================" << endl;

    system("pause");

    return 0;
}