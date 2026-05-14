//
// Created by aml on 15/09/2025.
//

#ifndef FUNCIONESAUXILIARES_H
#define FUNCIONESAUXILIARES_H

//funciones principales:
void ImprimirEncabezado(ofstream &reporte);
void ProcesarDatos(ofstream &reporte,ifstream &archivoReg,int &cantidadTelevidentes,
    int &TiempoPromedio,double &porcentajeMujeres);
void ImprimirEstadisticas(ofstream &reporte,int cantidadTelevidentes,
    int TiempoPromedio,double porcentajeMujeres);


//funciones secundarias:
void LeerImprimirNombre(ofstream &reporte,ifstream &archivoReg,char delimitador,
    char reemplazar,int espaciosBlanco);
void ImprimirNCaracteres(ofstream &reporte,char car, int size, bool salto);
void ImprimirEncabezadoRegistro(ofstream &rreporte);
void procesarTelevidente(ofstream &reporte,ifstream &archivoReg,int DNI,
    int &TiempoPromedio,int &cantidad,double &porcentajeMujeres,int &N_mujeres);
void ProcesarSexo(ofstream &reporte,char sexo);
int Leerfecha(ifstream &archivoReg);
int comprimirFecha(int dd,int mm,int aa);
int Leerfecha(ifstream &archivoReg);
void ProcesarFechaNacimiento(ofstream &reporte,int fechaNacimiento);
void ProcesarCompania(ofstream &reporte,char compania);
void procesarCanales(ofstream &reporte,ifstream &archivoReg,int &tiempo_Total);
int leerHora(ifstream &archivoReg);
void ImprimirDatos(ofstream &reporte,int horaFin,int horaInicio,int canal);
int ComprimirHora(int hh,int mm,int ss);
void ImprimirHora(ofstream &reporte,int horaInicio);
void ImprimirDatos(ofstream &reporte,int horaFin,int horaInicio,int canal,
    int &duracion);
void ImprimirTiempototal(ofstream &reporte,int tiempo_Total);
void procesarCantidadPromedio(int &TiempoPromedio,int fechaNacimiento,
    int tiempo_Total,int &cantidad);
void procesarMujeres(char sexo,char compania,double &porcentajeMujeres,
    int &N_mujeres);

#endif //FUNCIONESAUXILIARES_H
