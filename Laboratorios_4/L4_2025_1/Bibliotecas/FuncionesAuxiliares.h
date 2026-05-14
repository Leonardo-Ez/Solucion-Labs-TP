//
// Created by CompuCraft Lenovo i5 on 24/09/2025.
//

#ifndef L4_2025_1_FUNCIONESAUXILIARES_H
#define L4_2025_1_FUNCIONESAUXILIARES_H
//funcion principal:
void ProcesarImprimirDatos(ofstream &reporte,
    ifstream &arch,int *sumando1,int *sumando2,int *suma);

//funciones secundarias
void sumarNumerosGrandes(int *suma,int *sumando1,int *sumando2,
    int limite1,int limite2,int &limite3);
void copiar(int limite3,int *suma,int *sumando1);
void ImprimirSuma(ofstream &reporte,int *sumando1,int limite1);
void ImprimirNVecesCar(ofstream &reporte,int size,char car,bool salto);
int LeerSumando(ifstream &arch,int *sumando1);


#endif //L4_2025_1_FUNCIONESAUXILIARES_H