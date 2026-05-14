#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "Bibliotecas/FuncionesAuxiliares.h"
#define MAX_CANT 60

int main() {
    //apertura de archivos
    ifstream arch("ArchivosDeDatos/NumerosASumar.txt",ios::in);
    if (not arch.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<""<<endl;
        exit(1);
    }

    ofstream reporte("ArchivosDeReporte/Reporte.txt",ios::out);
    if (not reporte.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<""<<endl;
        exit(1);
    }

    //creacion de los arreglos:
    int numeroGrande1[MAX_CANT+1]{},numeroGrande2[MAX_CANT+1]{},
        totalGrande[MAX_CANT+1]{};

    ProcesarImprimirDatos(reporte,arch,numeroGrande1,numeroGrande2,totalGrande);


}