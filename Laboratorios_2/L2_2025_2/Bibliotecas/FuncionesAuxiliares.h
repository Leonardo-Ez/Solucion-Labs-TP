//
// Created by CompuCraft Lenovo i5 on 08/09/2025.
//

#ifndef L2_2025_2_FUNCIONESAUXILIARES_H
#define L2_2025_2_FUNCIONESAUXILIARES_H
//funciones principales:
void ImprimirEncabezado(ofstream &Reporte);
void ProcesarDatos(ifstream &Archivo,ofstream &Reporte, int &cantidadStreams,int &duracionTotal,
    double &IngresosTotales,char &letraCod,int &numCod,double &ingresosMayores);
void ImprimirResumenFinal(ofstream &reporte, int cantidadStreams,int duracionTotal,
    double IngresosTotales,char letraCod,int numCod,double ingresosMayores);

//funciones secundarias:
void ImprimirNVecesCaracter(ofstream &Reporte,char car,int size,bool salto);
void ProcesarCanal(int dd,ifstream &Arch,ofstream &reporte,int &i,int &cantidadStreams,int &duracionTotal,
    double &IngresosTotales,char &letraCod,int &numCod,double &ingresosMayores);
int comprimirFecha(int dd,int mm,int aa);
int comprimirHora(int hh,int mm,int ss);
int leerFechaIncompleta(ifstream &Arch,int dd);
void ImprimirEncabezadoCanal(ifstream &Arch,ofstream &reporte,
    char letraCodigo,int Codigo,int fechaCreacion,int i);
void EncabezadoCanal(ofstream &reporte, int i);
void leerImprimirNombre(ifstream &Arch,ofstream &reporte,int espaciosBlanco,
    char delimitador,bool mayuscula);
void imprimirFecha(ofstream &reporte,int fecha);
void ProcesarStreams(ifstream &Arch,ofstream &reporte,int &cantidadStreams,int &duracionTotal,
    double &IngresosTotales,char &letraCod,int &numCod,double &ingresosMayores,char letraCodigo,
    int Codigo);
void evaluarMayor(char &letraCod,int &numCod,double &ingresosMayores,
    double totalIngresos,char letraCodigo,int Codigo);
int leerFecha(ifstream &Arch);
int leerTiempo(ifstream &Arch);
void ImprimirDatos(ofstream &reporte,int tiempoEmitido,int fechaEmitido,
    int Reproducciones);
void ImprimirEncabezado_2(ofstream &reporte);
void ImprimirHora(ofstream &reporte,int tiempoEmitido);
void EvaluarUltimareproduccion(int fechaEmitido,int &fechaUltimo);
void imprimirResumenCanal(ofstream &reporte,int duracionTotal,
    int fechaUltimo,int totalReproducciones,double totalIngresos);


#endif //L2_2025_2_FUNCIONESAUXILIARES_H