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

    Statistics();

    void limpiar();
};
