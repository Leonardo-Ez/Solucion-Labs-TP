//
// Created by CompuCraft Lenovo i5 on 01/12/2025.
//

#ifndef FUNCIONESAUXILIARES_H
#define FUNCIONESAUXILIARES_H
void LeerPolaridades(const char *NombArch,struct Nodo *&inicio);
//funciones leerImprimir
char *LeerCadenaExacta(ifstream &arch,char car);
void LeerArchivoTextos(const char *NombArch,
        struct Nodo *inicio);
int CalcularPolaridad(struct Nodo *inicio,
    char *ptrSinProcesar);
char *LimpiarTexto(char *ptrSinProcesar);
int VerificarPolaridad(char *ptrProcesado,struct Nodo *inicio);
int BuscarPalabra(char *palabra,struct Nodo *inicio);
#endif //FUNCIONESAUXILIARES_H
