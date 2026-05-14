#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include <cstring>
#define MAX_ALUMNOS 100
#include "Bibliotecas/FuncionesAuxiliares.h"
#include "Bibliotecas/Alumno.h"
int main() {
    struct Alumno arrAlumnos[MAX_ALUMNOS]{};
    int numAlumnos;
    LeerDatosCalificaciones("ArchivosDeDatos/Calificaciones.txt",
        arrAlumnos,numAlumnos);
    LeerDatosAlumnos("ArchivosDeDatos/Alumnos.csv",
        arrAlumnos,numAlumnos);
    LeerDatosFacultades("ArchivosDeDatos/Facultades.txt",
        arrAlumnos,numAlumnos);
    ImprimirReporte("ArchivosDeReporte/ReporteDePagoPorAlumno.txt",
        arrAlumnos,numAlumnos);
    return 0;
}