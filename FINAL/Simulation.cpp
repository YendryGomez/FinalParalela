#include "Simulation.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <string>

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
    exportador.crearArchivo();

    srand((unsigned)time(NULL));

    int fila = rand() % grid.getFilas();
    int columna = rand() % grid.getColumnas();

    grid.cambiarEstado(fila, columna, INFECTADO);
}

void Simulation::simular()
{
    cout << "===== SIMULACION SIR =====" << endl;

    for (int diaActual = 1; diaActual <= dias; diaActual++)
    {
        cout << "\n==========================" << endl;
        estadisticas.dia = diaActual;

        cout << "DIA " << estadisticas.dia << endl;
        cout << "==========================" << endl;

        

        grid.mostrar();

        mostrarEstadisticas();

        guardarFrame(diaActual);

        simularDia();

        if (!hayInfectados())
        {
            cout << "\n==================================" << endl;
            cout << "La epidemia ha terminado." << endl;
            cout << "No quedan personas infectadas." << endl;
            cout << "==================================" << endl;
            break;
        }
        
    }
    exportador.cerrar();
}

void Simulation::simularDia()
{
    for (int i = 0; i < grid.getFilas(); i++)
    {
        for (int j = 0; j < grid.getColumnas(); j++)
        {
            Estado estado = grid.obtenerEstado(i, j);

            // Copiar el estado actual a la nueva matriz
            grid.cambiarEstadoNuevo(i, j, estado);

            // Si está infectado intenta contagiar a los vecinos
            if (estado == INFECTADO)
            {
                double r = (double)rand() / RAND_MAX;

                // Probabilidad de morir
                if (r < probMuerte)
                {
                    grid.cambiarEstadoNuevo(i, j, MUERTO);
                }
                // Probabilidad de recuperarse
                else if (r < probMuerte + probRecuperacion)
                {
                    grid.cambiarEstadoNuevo(i, j, RECUPERADO);
                }
                // Si no ocurre ninguna de las anteriores,
                // permanece infectado.

                for (int dx = -1; dx <= 1; dx++)
                {
                    for (int dy = -1; dy <= 1; dy++)
                    {
                        if (dx == 0 && dy == 0)
                            continue;

                        int nuevaFila = i + dx;
                        int nuevaColumna = j + dy;

                        if (grid.posicionValida(nuevaFila, nuevaColumna))
                        {
                            if (grid.obtenerEstado(nuevaFila, nuevaColumna) == SUSCEPTIBLE)
                            {
                                double r = (double)rand() / RAND_MAX;

                                if (r < probContagio)
                                {
                                    grid.cambiarEstadoNuevo(
                                        nuevaFila,
                                        nuevaColumna,
                                        INFECTADO);
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    grid.copiarNuevaMatriz();
}

void Simulation::mostrarEstadisticas()
{
    int diaActual = estadisticas.dia;

    estadisticas.limpiar();

    estadisticas.dia = diaActual;

    for (int i = 0; i < grid.getFilas(); i++)
    {
        for (int j = 0; j < grid.getColumnas(); j++)
        {
            switch (grid.obtenerEstado(i, j))
            {
            case SUSCEPTIBLE:
                estadisticas.susceptibles++;
                break;

            case INFECTADO:
                estadisticas.infectados++;
                break;

            case RECUPERADO:
                estadisticas.recuperados++;
                break;

            case MUERTO:
                estadisticas.muertos++;
                break;
            }
        }
    }

    cout << "\n----------------------------" << endl;

    // ← AQUÍ VA ESTA LÍNEA
    cout << "Dia registrado : " << estadisticas.dia << endl;

    cout << "Susceptibles : " << estadisticas.susceptibles << endl;
    cout << "Infectados   : " << estadisticas.infectados << endl;
    cout << "Recuperados  : " << estadisticas.recuperados << endl;
    cout << "Muertos      : " << estadisticas.muertos << endl;

    cout << "----------------------------" << endl;

    exportador.escribir(estadisticas);
}

bool Simulation::hayInfectados()
{
    for (int i = 0; i < grid.getFilas(); i++)
    {
        for (int j = 0; j < grid.getColumnas(); j++)
        {
            if (grid.obtenerEstado(i, j) == INFECTADO)
            {
                return true;
            }
        }
    }

    return false;
}

void Simulation::guardarFrame(int dia)
{
    std::ofstream archivo(
        "Frames/frame_" +
        std::to_string(dia) +
        ".txt"
    );

    if (!archivo.is_open())
    {
        std::cout << "No se pudo crear el frame "
            << dia << std::endl;
        return;
    }

    for (int i = 0; i < grid.getFilas(); i++)
    {
        for (int j = 0; j < grid.getColumnas(); j++)
        {
            archivo << grid.obtenerEstado(i, j);

            if (j < grid.getColumnas() - 1)
                archivo << " ";
        }

        archivo << "\n";
    }

    archivo.close();
}