#include "CSVExporter.h"

void CSVExporter::crearArchivo()
{
    archivo.open("estadisticas.csv");

    archivo << "Dia,"
        << "Susceptibles,"
        << "Infectados,"
        << "Recuperados,"
        << "Muertos\n";
}

void CSVExporter::escribir(const Statistics& datos)
{
    archivo << datos.dia << ","
        << datos.susceptibles << ","
        << datos.infectados << ","
        << datos.recuperados << ","
        << datos.muertos << "\n";
}

void CSVExporter::cerrar()
{
    archivo.close();
}