#include "Grid.h"
#include <iostream>

using namespace std;

// Constructor
Grid::Grid(int filas, int columnas)
{
    this->filas = filas;
    this->columnas = columnas;

    matriz.resize(filas + 2, vector<Estado>(columnas + 2, SUSCEPTIBLE));
    matrizNueva.resize(filas + 2, vector<Estado>(columnas + 2, SUSCEPTIBLE));

}

// Inicializa toda la matriz como susceptible
void Grid::inicializar()
{
    for (int i = 0; i < filas + 2; i++)
    {
        for (int j = 0; j < columnas + 2; j++)
        {
            matriz[i][j] = SUSCEPTIBLE;
            matrizNueva[i][j] = SUSCEPTIBLE;
        }
    }
}

// Muestra la matriz por consola
void Grid::mostrar()
{
    for (int i = 1; i <= filas; i++)
    {
        for (int j = 1; j <= columnas; j++)
        {
            switch (matriz[i][j])
            {
            case SUSCEPTIBLE:
                cout << "S ";
                break;

            case INFECTADO:
                cout << "I ";
                break;

            case RECUPERADO:
                cout << "R ";
                break;

            case MUERTO:
                cout << "D ";
                break;
            }
        }

        cout << endl;
    }
}
// Devuelve el estado de una persona
Estado Grid::obtenerEstado(int fila, int columna)
{
    return matriz[fila][columna];
}
Estado Grid::obtenerEstadoNuevo(int fila, int columna)
{
    return matrizNueva[fila][columna];
}
// Cambia el estado de una persona
void Grid::cambiarEstado(int fila, int columna, Estado nuevoEstado)
{
    matriz[fila][columna] = nuevoEstado;
}

// Devuelve el número de filas
int Grid::getFilas()
{
    return filas;
}

// Devuelve el número de columnas
int Grid::getColumnas()
{
    return columnas;
}

void Grid::cambiarEstadoNuevo(int fila, int columna, Estado nuevoEstado)
{
    matrizNueva[fila][columna] = nuevoEstado;
}

void Grid::copiarNuevaMatriz()
{
    matriz = matrizNueva;
}

bool Grid::posicionValida(int fila, int columna)
{
    return fila >= 1 &&
        fila <= filas &&
        columna >= 1 &&
        columna <= columnas;
}

int Grid::getBorde()
{
    return borde;
}