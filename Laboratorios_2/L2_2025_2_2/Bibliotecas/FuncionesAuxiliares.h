//
// Created by CompuCraft Lenovo i5 on 15/09/2025.
//

#ifndef L2_2025_2_2_FUNCIONESAUXILIARES_H
#define L2_2025_2_2_FUNCIONESAUXILIARES_H


//funciones Principales:
void ImprimirEncabezado(ofstream &reporte);
void ProcesarDatos(ofstream &reporte,ifstream &arch,int &cantidadStreams,
    int &duracionTotal,int &codigo,char &letraCodigo,
    double &IngresosPublicidad,double &MayoresIngresos);
void ImprimirResumenFinal(ofstream &reporte,int cantidadStreams,
    int duracionTotal,int codigo,char letraCodigo,
    double IngresosPublicidad,double MayoresIngresos);

//funciones Secundarias:
void procesarStreamer(ofstream &reporte,ifstream &arch,int &cantidadStreams,int &duracion,int dd,
    int &codigo,char &letraCodigo,double &Ingresos,double &MayoresIngresos,int &i);
int LeerFechaIncompleta(ifstream &arch,int dd);
int comprimirFecha(int dd,int mm,int aa);
void LeerImprimirNombre(ofstream &reporte,ifstream &arch,char delimitador,
    bool Mayuscula);
void LeerImprimirNombre(ofstream &reporte,ifstream &arch,char delimitador,
    bool Mayuscula,int espaciosBlanco);
void ImprimirEncabezadoCanal(ofstream &reporte, int i);
void ImprimirNvecesCar(ofstream &reporte,char car,int size,bool salto);
void ImprimirFecha(ofstream &reporte,int fecha);
void ProcesarDatosStreams(ofstream &reporte,ifstream &arch,
    double &ingresos,int &duracionF,int &cantidadStreams);
int LeerFecha(ifstream &arch) ;
int leerTiempo(ifstream &arch);
int comprimirHora(int hh,int mm,int ss);
void ImprimirDatos(ofstream &reporte,int fechaPublicado,int duracion,
    int Nreproducciones);
void ImprimrHora(ofstream &reporte,int duracion);
void CompararUltimaPublicacion(int fechaPublicado,int &ultimaFecha);
void ImprimirResumenCanal(ofstream &reporte,int duracionTotal,
    int ultimaFecha,int totalRep,double Ingresos);
void verificarMayorIngresos(double Ingresos,double &MayoresIngresos,char &letraCodigo,char  IniCod,
    int Num_codigo,int &codigo);
void ProcesarDatosStreams(ofstream &reporte,ifstream &arch,double &ingresos,int &duracionF);

#endif //L2_2025_2_2_FUNCIONESAUXILIARES_H