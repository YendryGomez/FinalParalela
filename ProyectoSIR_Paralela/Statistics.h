#pragma once

#include <vector>

class Statistics
{
public:

    int susceptibles;

    int infectados;

    int recuperados;

    int muertos;

    int dia;

    double R0;

    Statistics();

    void limpiar();
};
