#pragma once

#include <vector>

enum Estado
{
    SUSCEPTIBLE = 0,
    INFECTADO = 1,
    RECUPERADO = 2,
    MUERTO = 3
};

class Grid
{
private:
    int filas;
    int columnas;

    std::vector<std::vector<Estado>> matriz;
    std::vector<std::vector<Estado>> matrizNueva;

    int borde = 1;

public:
    Grid(int filas, int columnas);

    void inicializar();

    void mostrar();

    Estado obtenerEstado(int fila, int columna);
    Estado obtenerEstadoNuevo(int fila, int columna);

    void cambiarEstado(int fila, int columna, Estado nuevoEstado);

    void cambiarEstadoNuevo(int fila, int columna, Estado nuevoEstado);

    void copiarNuevaMatriz();

    bool posicionValida(int fila, int columna);

    int getFilas();

    int getColumnas();

    int getBorde();

};
