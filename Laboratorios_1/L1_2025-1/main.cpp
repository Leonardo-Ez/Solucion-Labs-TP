#include <iostream>
#include <iostream>
using namespace std;
#include "Biblioteca/FuncionesAuxiliares.h"



int main() {

    int fechaInicio,fechaFinal;
    fechaInicio = leerFecha();
    fechaFinal = leerFecha();

    imprimirEncabezado(fechaFinal,fechaInicio);
    ProcesarCompania();

}