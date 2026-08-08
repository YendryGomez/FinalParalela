#pragma once

#include <vector>
#include "Grid.h"
#include "Statistics.h"
#include "CSVExporter.h"
#include "Block.h"

class Simulation
{
private:

    Grid grid;

    Statistics estadisticas;

    CSVExporter exportador;

    std::vector<Block> bloques;

    int dias;

    double probContagio;

    double probRecuperacion;

    double probMuerte;
    
    int nuevosContagios;
public:

    Simulation(int filas, int columnas, int dias);

    void inicializar();

    void simular();

    void simularDia();

    void procesarBloque(const Block& bloque);

    void mostrarEstadisticas();

    bool hayInfectados();

    void dividirEnBloques(int numHilos);

    void crearCSV(const std::string& nombre);

    void guardarFrame(int dia);
};