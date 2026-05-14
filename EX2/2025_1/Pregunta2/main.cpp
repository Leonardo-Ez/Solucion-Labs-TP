#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include <cstring>
#include "Biblioteca/FuncionesAuxiliares.h"
#include "Biblioteca/Nodo.h"
#include "Biblioteca/Lista.h"
int main() {
    //variables principales:
    struct Lista listaDron1{};
    struct Lista listaDron2{};
    char Dron1[20]="IP6-005",Dron2[20]="PK4-003";
    //SolicitarIdentificacionDrones(Dron1,Dron2);
    LeerDatosArchivoInfracciones("ArchivosDeDatos/infracciones_drones.csv",Dron1,Dron2,listaDron1,
        listaDron2);
    ImprimirDatos("",
        listaDron1,listaDron2,Dron1,Dron2);
    return 0;
}
