#include "Simulation.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <random>
#include <omp.h>
#include <fstream>
#include <iomanip>

using namespace std;

Simulation::Simulation(int filas, int columnas, int dias)
    : grid(filas, columnas)
{
    this->dias = dias;

    probContagio = 0.30;
    probRecuperacion = 0.10;
    probMuerte = 0.01;
}

void Simulation::inicializar()
{
    grid.inicializar();

    

    srand((unsigned)time(NULL));

    int fila = rand() % grid.getFilas();
    int columna = rand() % grid.getColumnas();

    grid.cambiarEstado(fila, columna, INFECTADO);

    dividirEnBloques(omp_get_max_threads());
}

void Simulation::simular()
{
    cout << "==========================================" << endl;
    cout << "        SIMULACION SIR PARALELA" << endl;
    cout << "==========================================" << endl;

    for (int diaActual = 1; diaActual <= dias; diaActual++)
    {
        estadisticas.dia = diaActual;

        cout << "\n==========================================" << endl;
        cout << "DIA " << diaActual << endl;
        cout << "==========================================" << endl;

        grid.mostrar();

        mostrarEstadisticas();

        guardarFrame(diaActual);

        simularDia();

        if (!hayInfectados())
        {
            cout << "\n==========================================" << endl;
            cout << "La epidemia ha terminado." << endl;
            cout << "==========================================" << endl;
            break;
        }
    }

    exportador.cerrar();
}

void Simulation::simularDia()
{
    

#pragma omp parallel for schedule(static)

    for (int b = 0; b < (int)bloques.size(); b++)
    {
        procesarBloque(bloques[b]);
    }

    grid.copiarNuevaMatriz();
}

void Simulation::mostrarEstadisticas()
{
    int diaActual = estadisticas.dia;

    estadisticas.limpiar();
    estadisticas.dia = diaActual;

    int susceptibles = 0;
    int infectados = 0;
    int recuperados = 0;
    int muertos = 0;

#pragma omp parallel for reduction(+:susceptibles,infectados,recuperados,muertos)
    for (int i = 0; i < grid.getFilas(); i++)
    {
        for (int j = 0; j < grid.getColumnas(); j++)
        {
            switch (grid.obtenerEstado(i, j))
            {
            case SUSCEPTIBLE:
                susceptibles++;
                break;

            case INFECTADO:
                infectados++;
                break;

            case RECUPERADO:
                recuperados++;
                break;

            case MUERTO:
                muertos++;
                break;
            }
        }
    }

    estadisticas.susceptibles = susceptibles;
    estadisticas.infectados = infectados;
    estadisticas.recuperados = recuperados;
    estadisticas.muertos = muertos;

    cout << "\n----------------------------" << endl;
    cout << "Dia : " << estadisticas.dia << endl;
    cout << "Susceptibles : " << susceptibles << endl;
    cout << "Infectados   : " << infectados << endl;
    cout << "Recuperados  : " << recuperados << endl;
    cout << "Muertos      : " << muertos << endl;
    cout << "----------------------------" << endl;

    exportador.escribir(estadisticas);
}

bool Simulation::hayInfectados()
{
    bool existe = false;

#pragma omp parallel for reduction(||:existe)
    for (int i = 0; i < grid.getFilas(); i++)
    {
        for (int j = 0; j < grid.getColumnas(); j++)
        {
            if (grid.obtenerEstado(i, j) == INFECTADO)
            {
                existe = true;
            }
        }
    }

    return existe;
}
void Simulation::dividirEnBloques(int numHilos)
{
    bloques.clear();

    int filas = grid.getFilas();
    int columnas = grid.getColumnas();

    int bloquesPorLado = (int)std::sqrt(numHilos);

    if (bloquesPorLado * bloquesPorLado != numHilos)
    {
        bloquesPorLado = 1;
    }

    int altoBloque = filas / bloquesPorLado;
    int anchoBloque = columnas / bloquesPorLado;

    int id = 0;

    for (int i = 0; i < bloquesPorLado; i++)
    {
        for (int j = 0; j < bloquesPorLado; j++)
        {
            Block bloque;

            bloque.idHilo = id++;

            bloque.filaInicio = i * altoBloque;
            bloque.filaFin = (i == bloquesPorLado - 1)
                ? filas - 1
                : (i + 1) * altoBloque - 1;

            bloque.columnaInicio = j * anchoBloque;
            bloque.columnaFin = (j == bloquesPorLado - 1)
                ? columnas - 1
                : (j + 1) * anchoBloque - 1;

            bloques.push_back(bloque);
        }
    }

    cout << "\n==================================" << endl;
    cout << "Bloques creados : " << bloques.size() << endl;
    cout << "==================================" << endl;
}

void Simulation::procesarBloque(const Block& bloque)
{
    std::random_device rd;

    std::mt19937 gen(rd() + bloque.idHilo);

    std::uniform_real_distribution<double> dist(0.0, 1.0);

    for (int i = bloque.filaInicio; i <= bloque.filaFin; i++)
    {
        for (int j = bloque.columnaInicio; j <= bloque.columnaFin; j++)
        {
            Estado estado = grid.obtenerEstado(i, j);

            grid.cambiarEstadoNuevo(i, j, estado);

            if (estado == INFECTADO)
            {
                double r = dist(gen);

                if (r < probMuerte)
                {
                    grid.cambiarEstadoNuevo(i, j, MUERTO);
                }
                else if (r < probMuerte + probRecuperacion)
                {
                    grid.cambiarEstadoNuevo(i, j, RECUPERADO);
                }

                for (int dx = -1; dx <= 1; dx++)
                {
                    for (int dy = -1; dy <= 1; dy++)
                    {
                        if (dx == 0 && dy == 0)
                            continue;

                        int nf = i + dx;
                        int nc = j + dy;

                        if (grid.posicionValida(nf, nc))
                        {
                            if (grid.obtenerEstado(nf, nc) == SUSCEPTIBLE)
                            {
                                double r2 = dist(gen);

                                if (r2 < probContagio)
                                {
                                    grid.cambiarEstadoNuevo(
                                        nf,
                                        nc,
                                        INFECTADO);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void Simulation::crearCSV(const std::string& nombre)
{
    exportador.crearArchivo(nombre);
}



void Simulation::guardarFrame(int dia)
{
    std::ofstream archivo(
        "Frames/frame_" +
        std::to_string(dia) +
        ".txt");

    for (int i = 0; i < grid.getFilas(); i++)
    {
        for (int j = 0; j < grid.getColumnas(); j++)
        {
            archivo << grid.obtenerEstado(i, j) << " ";
        }

        archivo << "\n";
    }

    archivo.close();
}