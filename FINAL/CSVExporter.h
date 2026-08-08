#pragma once

#include <fstream>
#include "Statistics.h"

class CSVExporter
{
public:

    void crearArchivo();

    void escribir(const Statistics& datos);

    void cerrar();

private:

    std::ofstream archivo;
};