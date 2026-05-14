//
// Created by CompuCraft Lenovo i5 on 29/10/2025.
//

#ifndef FUNCIONESAUXILIARES_H
#define FUNCIONESAUXILIARES_H
//funciones Principales
void InicializarCadenaPlacas(char **placasEmpresas);
void LeerDatosArchivoEmpresas(const char *NombArch,
        int *dni,char **nombreEmpresas,char **distritoEmpresas,
        int &numEmpresas);
void LeerDatosPlacasRegistradas(const char *NombArch,
        int *dni,char **placasEmpresas,int numEmpresas);
void ReportePruebaImpresion(const char*NombArch,
        int *dni,char **nombreEmpresas,char **distritoEmpresas,
        char **placasEmpresas,int numEmpresas);
void LeerDatosArchivoInfrac(const char*NombArch,
        char *codLetInfracc,int *codNumInfracc,
        double *multasInfracc,int &numInfracc);
void VerificarLecturaInfracc(const char*NombArch,
        char *codLetInfracc,int *codNumInfracc,
        double *multasInfracc,int numInfracc);
void LeerDatosArchivoInfraccionesCometidas(const char*NombArch,
        char **placasEmpresas,int numEmpresas,int *fechaAntigua,int *fechaPagoReciente,
        int *cantidadFaltas,double *totalPagoLeve,double *totalPagadoGraves,
        double *totalPagadoMuyGraves,char *codLetInfracc,
        int *codNumInfracc,double *multasInfracc,int numInfracc);
void OrdenarArreglos(int *dni,char **nombreEmpresas,char **distritoEmpresas,
        char **placasEmpresas,int *fechaAntigua,int *fechaPagoReciente,
        int *cantidadFaltas,double *totalPagoLeve,double *totalPagadoGraves,
        double *totalPagadoMuyGraves,int numEmpresas);
void ImprimirReporte(const char *NombArch,
    int *dni,char **nombreEmpresas,char **distritoEmpresas,
    char **placasEmpresas,int *fechaAntigua,int *fechaPagoReciente,
    int *cantidadFaltas,double *totalPagoLeve,double *totalPagadoGraves,
    double *totalPagadoMuyGraves,int numEmpresas);

//funciones Secundarias
void ImprimirFecha(ofstream &reporte,int fecha);
void ImprimirNvecesCar(ofstream &reporte,char car,int size,bool salto);
void ImprimirEncabezado(ofstream &reporte);
void Intercambiar_int(int &dato1,int &dato2);
void Intercambiar_double(double &dato1,double &dato2 );
void Intercambiar_ptr_char(char *&dato1,char *&dato2 );
void ProcesarTotales(double *totalPagoLeve, double *totalPagadoGraves,
    double *totalPagadoMuyGraves, double *multasInfracc,
    int posInfracc, int posEmpresa, char lInfrac);
void ProcesarMasAntigua(int &fechaAntigua,int fecha);
void ProcesarPagoReciente(int &fechaPagoReciente,int fechaPago);
int LeerFechaIncompleta(ifstream &arch,int dd);
int BuscarPlacas(char **placasEmpresas,int numEmpresas,char *placa);
void Concatenar(char *placasEmpresas,char *placa);
void copiarPlaca(char *placaComp,const char *listaDePlacas,int i);
int BuscarInt(int *arrInt,int numDatos,int aBuscar);
bool VerificarSiEstaLaPlaca(const char *placasEmpresas,char *placa);
char *LeerCadenaExacta(ifstream &arch,char delimitador,bool mayusculas);
#endif //FUNCIONESAUXILIARES_H
