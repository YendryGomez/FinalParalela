#pragma once

#include <fstream>
#include <string>
#include "Statistics.h"

class CSVExporter
{
public:

    void crearArchivo(const std::string& nombre);

    void escribir(const Statistics& datos);

    void cerrar();

private:

    std::ofstream archivo;
};