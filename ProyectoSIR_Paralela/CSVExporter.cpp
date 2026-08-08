#include "CSVExporter.h"

void CSVExporter::crearArchivo(const std::string& nombre)
{
    archivo.open(nombre);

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
    if (archivo.is_open())
        archivo.close();
}