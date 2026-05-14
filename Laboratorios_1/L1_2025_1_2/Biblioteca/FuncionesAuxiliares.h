//
// Created by CompuCraft Lenovo i5 on 06/09/2025.
//

#ifndef L1_2025_1_2_FUNCIONESAUXILIARES_H
#define L1_2025_1_2_FUNCIONESAUXILIARES_H

void leerImprimirEncabezado(int &fechaInicial1,int &fechaInicial2);
void procesarInfracciones(int fechaInicial1,int fechaInicial2);
void ImprimirCarNVeces(char car,int size,bool salto);
void procesarComania(int DNI,int i,int fechaInicial1,int fechaInicial2,double &totalPAGO);
void leerImprimirNombre(int espaciosBlanco,char delimitador,char reemplazar);
void procesarTipo(char tipo);
int leerHora();
void imprimirHora(int horaComprimida);
int comprimirHora(int hh,int mm,int ss);
int leerfecha();
void ImprimirFecha(int FechaComprimida);
void procesarInfracciones(int fecha,int hora,int placa1,
    int placa2,char tipoInfraccion,char tipoPlaca,
    int fechaInicial1,int fechaInicial2,double &totalPAGO);
double imprimirTipoInfrac(char tipoInfraccion);
double procesarIncrementos(double multa,char tipoPlaca,int fecha,
    int hora,int fechaInicial1,int fechaInicial2);
double CalcularPortipo(char tipoPlaca,double multa);
double CalcularPorHora(int hora,double multa);
double CalcularPorFecha(int fecha,int fechaInicial1,int fechaInicial2,double multa);
void ProcesarPago(double totalPagoCompania,double &mayor,
    double &menor,int &DNImayor,int &DNImenor,int DNI);
void imprimirMayorMenor(double &mayor,
    double &menor,int &DNImayor,int &DNImenor);
#endif //L1_2025_1_2_FUNCIONESAUXILIARES_H