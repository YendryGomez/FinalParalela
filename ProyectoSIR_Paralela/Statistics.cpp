#include "Statistics.h"

Statistics::Statistics()
{
    limpiar();
}
void Statistics::limpiar()
{
    

    susceptibles = 0;
    infectados = 0;
    recuperados = 0;
    muertos = 0;
    R0 = 0.0;
}