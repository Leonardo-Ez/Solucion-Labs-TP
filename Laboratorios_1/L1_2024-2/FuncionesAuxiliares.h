//
// Created by CompuCraft Lenovo i5 on 20/08/2025.
//

#ifndef L1_2024_2_FUNCIONESAUXILIARES_H
#define L1_2024_2_FUNCIONESAUXILIARES_H
#include <iosfwd>

int leerfecha(ifstream &Arch);
void descomprimirfecha(ofstream &Arch,int fecha);
void ImprimirEncabezado(ofstream &ArchReporte,int fecha);
void ImprimirCaracterNVeces(ofstream &ArchReporte,int size,char car,
    bool salto);
void leerImprimirTexto(ofstream &ArchReporte,ifstream &Arch,int size,
    char delimitador);
void leerHora(int &hh,int &mm,int &ss,ifstream &Arch);
void leerDireccion(int &gg,int &min,int &seg,ifstream &Arch);
void imprimirEncabezadoRuta(ofstream &ArchReporte);
void imprimir_Hora(int hh_in,int mm_in,int ss_in,ofstream &ArchReporte);
double CalcularTiempo(int hh,int mm,int ss);
double comprimirDireccion(int gg,int min,int seg);
double calcularPago(double distancia);
#endif //L1_2024_2_FUNCIONESAUXILIARES_H