//
// Created by CompuCraft Lenovo i5 on 21/08/2025.
//

#ifndef L1_2024_2_2_FUNCIONESAUXILIARES_H
#define L1_2024_2_2_FUNCIONESAUXILIARES_H

void leerImprimirFecha();
void ImprimirEncabezado();
void ImprimirNVecesCaracter(char car,int size,bool salto);
void ProcesarRepartidores(int &DNI_Mayor,int &DNI_Menor,
    double &distancia_Mayor,double &distancia_Menor);
void ImprimirNombre(int DNI);
void LeerImprimirNombre(int espacioBlanco);
void ProcesarRuta(int &DNI_Mayor,int &DNI_Menor,
    double &distancia_Mayor,double &distancia_Menor,int DNI);
void ImprimirEncabezadoRuta();
void leerHora(int &hh,int &mm,int &ss);
int comprimirHora(int hh,int mm,int ss);
void imprimirHora(int hh,int mm,int ss);
double calcularImprimirDistancia(int horaInicio,
    int horaFin,double velocidad);
double calcularX(double distancia,double angulo);
double calcularY(double distancia,double angulo);
double leerComprimirAngulo(int &gg,int &min,int &seg);
double CalcularPago(double distancia);
void mayorDistancia(int &DNI_Mayor,double &distancia_Mayor,
    int DNI,double distancia);
void  menorDistancia(int &DNI_Menor,double &distancia_Menor,
    int DNI,double distancia);
void ImprimirRepartidorMayorRecorrido(int DNI_Mayor,double distancia_Mayor);
void ImprimirRepartidorMenorRecorrido(int DNI_Menor,double distancia_Menor);

#endif //L1_2024_2_2_FUNCIONESAUXILIARES_H