/*
 *Creado por: Hector Leonardo Bonifacio Espinoza
 * Descripción: Programa que emite citas de las consultas medicas
 */
#include <iostream>
#include <iomanip>
using namespace std;
#include "Biblioteca/FuncionesAuxiliares.h"

int main() {
    cout.precision(2);
    cout << fixed;
    EmitirEncabezado();
    LeerProcesarDatos();

}