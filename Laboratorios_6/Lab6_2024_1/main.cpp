#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "Bibliotecas/FuncionesAuxiliares.h"
#define MAX_ALUMNOS 100
int main() {
    //variables principales:
    int codigoFacultad;
    //variables del archivo de calificaciones:
    int arrCodigoAlumnos[MAX_ALUMNOS],arrNumCursos[MAX_ALUMNOS]{},
        numAlumnos;
    double arrSumaPonderada[MAX_ALUMNOS]{},arrNumCreditos[MAX_ALUMNOS]{};
    //funciones principales
    //solicitar codigo facultad:
    codigoFacultad=SolicitarCodigo();
    leerDatosArchivos("ArchivosDeDatos/Calificaciones.txt",
        arrCodigoAlumnos,arrNumCreditos,arrSumaPonderada,arrNumCursos,
            numAlumnos);
    ImprimirReporte("ArchivosDeDatos/Alumnos.txt","ArchivosDeReporte/ReporteDePagoPorAlumno.txt",
        "ArchivosDeDatos/Facultades.txt",codigoFacultad,
        arrCodigoAlumnos,arrNumCreditos,arrSumaPonderada,arrNumCursos,
        numAlumnos);
    return 0;
}
