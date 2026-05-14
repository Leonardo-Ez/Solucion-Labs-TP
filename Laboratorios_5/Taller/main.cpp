#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "Bibliotecas/FuncionesAuxiliares.h"
#define MAX_CANALES 150
#define MAX_ETIQUETAS 120
#define MAX_ETIQUETAS_CANALES 600
int main() {
    //variables principales:
    //variables de los canales:
    int numCod[MAX_CANALES],numCanales;
    char letraCod[MAX_CANALES];
    double ratingCalidad[MAX_CANALES];
    //varuables de etiquetas
    int codEtiqueta[MAX_ETIQUETAS],duracion[MAX_CANALES],numEtiquetas;
    //variables etiquetas en canales
    int  numCanalEtiqueta[MAX_ETIQUETAS_CANALES],codEtiquetasCanales[MAX_ETIQUETAS_CANALES],
        numEtiquetasEnCanales;
    char letraCanalEtiqueta[MAX_ETIQUETAS_CANALES];
    //funciones principales
    LeerDatosArchivoCanales("ArchivosDeDatos/Canales.txt",numCod,letraCod,
        ratingCalidad,numCanales);
    LecturaDeArchivoEtiquetas("ArchivosDeDatos/Etiquetas.txt",codEtiqueta,duracion,numEtiquetas);
    LecuraDeArchivoEtiqEnCanales("ArchivosDeDatos/EtiquetasEnCanales.txt",numCanalEtiqueta,letraCanalEtiqueta,
            codEtiquetasCanales,numEtiquetasEnCanales);

    return 0;
}