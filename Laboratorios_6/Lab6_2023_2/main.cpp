#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "Bibliotecas/FuncionesAuxiliares.h"
#define MAX_ALUMNOS 100
#define MAX_CURSOS 50
#define MAX_ESCALAS 30
int main() {
    //variables auxiliares
    int aaCiclo;
    //variables de alumnos:
    int codigosAlumnos[MAX_ALUMNOS],numAlumnos;
    char escalasAlumnos[MAX_ALUMNOS];
    //a completar:
    int NCursos[MAX_ALUMNOS]{};
    double creditosAlumnos[MAX_ALUMNOS]{},montosPagado[MAX_ALUMNOS]{};
    //variables de cursos:
    int codigoCursos[MAX_CURSOS],numCursos;
    double creditosCurso[MAX_CURSOS];
    //variables de escalas:
    int aaCiclos[MAX_ESCALAS],numEscalas;
    char escalas[MAX_ESCALAS];
    double costoCreditos[MAX_ESCALAS];
    //funciones principales:
    aaCiclo=SolicitaraaCiclo();
    LeerDatosArchivoAlumnos("ArchivosDeDatos/Alumnos.txt",
        codigosAlumnos,escalasAlumnos,numAlumnos);
    LeerDatosArchivoCursos("ArchivosDeDatos/Cursos.txt",
        codigoCursos,creditosCurso,numCursos);
    LeerDatosArchivoEscalas("ArchivosDeDatos/Escalas.txt",
        aaCiclos,escalas,costoCreditos,numEscalas);
    CompletarDatosArcivoMatriculas("ArchivosDeDatos/Matricula.txt",
        codigosAlumnos,escalasAlumnos,numAlumnos,NCursos,creditosAlumnos,montosPagado,
        codigoCursos,creditosCurso,numCursos,aaCiclos,escalas,costoCreditos,numEscalas,
        aaCiclo);
    EmitirReporte("ArchivosDeReporte/ReporteDePagoPorAlumno.txt",
        "ArchivosDeDatos/AlumnosNombres.txt",
        "ArchivosDeDatos/AlumnosApellidos.txt",
        codigosAlumnos,NCursos,creditosAlumnos,escalasAlumnos,montosPagado,numAlumnos,aaCiclo);
    EmitirReporte2("ArchivosDeReporte/ReporteDePagoPorAlumno2.txt",
        "ArchivosDeDatos/AlumnosNombres.txt",
        "ArchivosDeDatos/AlumnosApellidos.txt",
        codigosAlumnos,NCursos,creditosAlumnos,escalasAlumnos,montosPagado,numAlumnos,aaCiclo);

    return 0;
}