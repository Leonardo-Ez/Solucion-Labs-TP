//
// Created by CompuCraft Lenovo i5 on 17/10/2025.
//

#ifndef LAB6_2025_1_FUNCIONESAUXILIARES_H
#define LAB6_2025_1_FUNCIONESAUXILIARES_H
//funciones principales;
void LeerDatosArchivoTablaInfrac(const char *NombArch,
        int *arrCodInfrac,double *arrMultasInfrac,
        int &numInfracciones);
void TestLecturaTablaInfracc(const char *NombArch,
        int *arrCodInfrac,double *arrMultasInfrac,
        int numInfracciones);
void LecturaArchivoInfracCometidas(const char *NombArch,const char *NombPlacasReg,
        int *arrDni,int *arrMasMultaAntigua,double *arrTotalMultas,double *arrTotalPagadas,
        int *arrUltimaPendiente,double *arrTotalPendientes,int &numDni,
        int *arrCodInfrac,double *arrMultasInfrac,
        int numInfracciones);
void ImprimirReporte(const char *NombArch,const char *NombPlacasReg,
        int *arrDni,int *arrMasMultaAntigua,double *arrTotalMultas,double *arrTotalPagadas,
        int *arrUltimaPendiente,double *arrTotalPendientes,int numDni);
//funciones secundarias
bool CompararPlacaLista(char *listaPlacas,int nPlacas,const char *placa);
bool CompararPlacas(const char *placa,const char *placa1);
void ImprimirFecha(ofstream &reporte,int fecha);
void ImprimirEncabezadoReporte(ofstream &reporte);
void ImprimirDatos(int *arrDni, int *arrMasMultaAntigua, double *arrTotalMultas, double *arrTotalPagadas,
        int *arrUltimaPendiente, double *arrTotalPendientes, int numDni, ifstream &arch, ofstream &reporte,
        double &totalMultas, double &totalPagadas, double &totalPendientes);
void ImprimirTotales(ofstream &reporte, double totalMultas,
        double totalPagadas, double totalPendientes);
int InsertarOrdenadoDNI(int *arrDni,int &numDni,int dni,int *arrMasMultaAntigua,double *arrTotalMultas,
                                int *arrUltimaPendiente,double *arrTotalPagadas,double *arrTotalPendientes);
void obtenerPlaca(const char *listaPlacas,int n,char *placa1);
void BuscarImprimirPlacas(ofstream &reporte,ifstream &arch,
        int arrDni);
void agregarPlaca(char *listaPlacas,const char *placa);
int ContarPlacas(const char *listaPlacas);
int LeerFechaIncompleta(ifstream &arch,int dd);
int ComprimirFecha(int dd,int mm,int aa);
int LeerPlaca(ifstream &arch);
int LeerFecha(ifstream &arch);
void ImprimirEnArchivo(ofstream &reportePlac,
        int dni,char letraPlaca,int placa);
void ImprimirPlaca(ofstream &reportePlac,int placa);
int busquedaInt(int *arr,int numDatos,int aBuscar);
int BusquedaBinariaInt(int *arr,int aBuscar,
        int numDatos);
void EvaluarMultaAntigua(int &arrMasMultaAntigua,int fecha);
void EvaluarUltimaPagada(int &arrUltimaPendiente,int fechaPago);
void ImprimirNVecesCar(ofstream &reporte,char car,int size,bool salto);
void InsertarOrdenado(int cod,double multa,
        int *arrCodInfrac,double *arrMultasInfrac,int &numInfracciones);
void DescarteDeTexto(ifstream &arch,char delimitador);
#endif //LAB6_2025_1_FUNCIONESAUXILIARES_H