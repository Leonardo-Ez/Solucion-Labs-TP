//
// Created by CompuCraft Lenovo i5 on 22/10/2025.
//

#ifndef FUNCIONESAUXILIARES_H
#define FUNCIONESAUXILIARES_H
//funciones principales:
int SolicitaraaCiclo();
void LeerDatosArchivoAlumnos(const char *NombArch,
        int *codigos,char *escalas,int &numAlumnos);
void LeerDatosArchivoCursos(const char *NombArch,
        int *codigoCursos,double *creditosCurso,int &numCursos);
void LeerDatosArchivoEscalas(const char *NombArch,
        int *aaCiclos,char *escalas,double *costoCreditos,int &numEscalas);
void CompletarDatosArcivoMatriculas(const char *NombArch,
        int *codigosAlumnos,char *escalasAlumnos,int numAlumnos,int *NCursos,
        double *creditosAlumnos,double *montosPagado,
        int *codigoCursos,double *creditosCurso,int numCursos,
        int *aaCiclos,char *escalas,double *costoCreditos,int numEscalas,int aaCiclo);
void modificaTexto(char *NombreAlumno,char *ApellidoMaterno);
void EmitirReporte(const char *NombReporte,const char *NombNombres,const char *NombreApellidos,
        int *codigosAlumnos,int *NCursos,double *creditosAlumnos,
        char *escalasAlumnos,double *montosPagado,int numAlumnos,
        int aaCiclo);
void EmitirReporte2(const char *NombReporte,const char *NombNombres,const char *NombreApellidos,
        int *codigosAlumnos,int *NCursos,double *creditosAlumnos,
        char *escalasAlumnos,double *montosPagado,int numAlumnos,
        int aaCiclo);
//funciones secundarias
void ImprimirNombreApellido(ofstream &reporte,ifstream &archNombres,ifstream &archApellidos);
void ImprimirNVecesCar(ofstream &reporte,char car,int size,bool salto);
void BuscarImprimirNombre(ofstream &reporte,ifstream &archApellidos,
    ifstream &archNombres,int codigosAlumno);
void DescarteApellido(ifstream &archApellidos,int numDescarte);
void ReiniciarChar(char *NombreAlumno);
void CopiarTexto(char *Nombre1,char *Nombre2);
void InsertarOrdenadoCursos(int *codigoCursos,double *creditosCurso,
    int &numCursos,int codigo,double creditos);
double CalcularCreditos(int aaCiclo,char escala,
                    int *aaCiclos,char *escalas,
                    double *costoCreditos,int numEscalas);
void InsertarOrdenadoAlumnos(int *codigos,char *escalas,
    int &numAlumnos,int cod,char escala);
int BusquedaBinariaInt(int *arrInt,int numDatos,int aBuscar);
void DescarteDeTexto(ifstream &arch,char delimitador);

#endif //FUNCIONESAUXILIARES_H
