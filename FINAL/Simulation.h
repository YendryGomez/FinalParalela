#pragma once

#include "Grid.h"
#include "Statistics.h"
#include "CSVExporter.h"

class Simulation
    
{
private:
    Grid grid;
    Statistics estadisticas;
    CSVExporter exportador;
    int dias;

    double probContagio;
    double probRecuperacion;
    double probMuerte;

public:

    Simulation(int filas, int columnas, int dias);

    void inicializar();

    void simular();

    void simularDia();

    void mostrarEstadisticas();

    bool hayInfectados();

    void guardarFrame(int dia);
};

