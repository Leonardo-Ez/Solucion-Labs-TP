#include <iostream>
#include <iomanip>
using namespace std;
#include  "Biblioteca/FuncionesAuxiliares.h"

int main() {
    int DNI_Mayor,DNI_Menor;
    double distancia_Mayor=0,distancia_Menor=99999999999;
    //lectura de entrada:
    ImprimirEncabezado();
    ProcesarRepartidores(DNI_Mayor,DNI_Menor,distancia_Mayor,distancia_Menor);
    ImprimirNVecesCaracter('/',188,true);
    ImprimirRepartidorMayorRecorrido(DNI_Mayor,distancia_Mayor);
    ImprimirRepartidorMenorRecorrido(DNI_Menor,distancia_Menor);

}