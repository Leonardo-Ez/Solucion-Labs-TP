//
// Created by CompuCraft Lenovo i5 on 21/10/2025.
//

#ifndef LAB6_2024_1_FUNCIONESAUXILIARES_H
#define LAB6_2024_1_FUNCIONESAUXILIARES_H
//funciones principales
int SolicitarCodigo();
void leerDatosArchivos(const char *NombArch,
        int *arrCodigoAlumnos,double *arrNumCreditos,double *arrSumaPonderada,
        int *arrNumCursos,
            int &numAlumnos);
void ImprimirReporte(const char *NombArch,const char *NombReporte,const char *NombArchFacultd,int codigoFacultad,
    int *arrCodigoAlumnos,double *arrNumCreditos,double *arrSumaPonderada,
    int *arrNumCursos,int numAlumnos);
//funciones secundarias
void ImprimirEncabezado(ofstream &reporte);
void ImprimirFacultad(ofstream &reporte,int codigoFacultad,
    const char *NombArch) ;
int MedirCaracteres(char *NombreFacultad);
void LeerNombreAlumno(ifstream &arch,char *NombreAlumno);
void LeerNombre(ifstream &arch,char *nombre,char delimitador);
void Concatenar(char *NombreAlumno,char *apellido1);
void ImprimirNVecesCar(ofstream &reporte,char car,int size,bool salto);
void InsertarOrdenado(int *arrCodigoAlumnos,double *arrNumCreditos,int *arrNumCursos,
                    double *arrSumaPonderada,int &numAlumnos,int codAlumno,double creditosCurso,
                    int nota);
void DescarteDeTexto(ifstream &arch,char delimitador);
int BusquedaBinariaInt(int *arr,int numDatos,int aBuscar);
#endif //LAB6_2024_1_FUNCIONESAUXILIARES_H