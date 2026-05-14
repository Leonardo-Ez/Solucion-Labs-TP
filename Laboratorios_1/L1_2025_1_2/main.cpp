/** Autor: Hector Leonardo Bonifacio Espinoza
 *  Descripcion: Programa que procesa los datos y emite un reporte de ultas a companias
 * en un rango de fecha determinado
 */
#include <iostream>
#include <iomanip>
using namespace std;
#include "Biblioteca/FuncionesAuxiliares.h"
#define MAX_CAR 188

int main() {
    int fechaInicial1,fechaInicial2;

    leerImprimirEncabezado(fechaInicial1,fechaInicial2);
    procesarInfracciones(fechaInicial1,fechaInicial2);

    return 0;
}