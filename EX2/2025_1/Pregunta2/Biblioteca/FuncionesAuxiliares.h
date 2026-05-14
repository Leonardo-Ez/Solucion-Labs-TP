//
// Created by CompuCraft Lenovo i5 on 26/11/2025.
//

#ifndef FUNCIONESAUXILIARES_H
#define FUNCIONESAUXILIARES_H
//funciones principales:
void SolicitarIdentificacionDrones(char *&Dron1,char *&Dron2);
void LeerDatosArchivoInfracciones(const char *NombArch,
    const char *Dron1,const char *Dron2,
    struct Lista &listaDron1,struct Lista &listaDron2);
void ImprimirDatos(const char *NombArch,
        struct Lista listaDron1,
        struct Lista listaDron2,
        const char *Dron1,
        const char *Dron2);
//funciones secundarias:
bool ValidarSiestaVacio(struct Lista listaDron);
void InsertarEnLista(struct Infraccion nuevaInfraccion,
    struct Lista &listaDron);
char *LeerCadenaExacta(ifstream &arch,char delimitador);
char *SolicitarCodigo(int numDron);
#endif //FUNCIONESAUXILIARES_H
