//
// Created by CompuCraft Lenovo i5 on 13/10/2025.
//

#ifndef TALLER_FUNCIONESAUXILIARES_H
#define TALLER_FUNCIONESAUXILIARES_H

//funciones principales
void LeerDatosArchivoCanales(const char *NombArch,
    int *numCod,char *letraCod,double *ratingCalidad,int &numCanales);
void LecturaDeArchivoEtiquetas(const char *NombArch,
    int *codEtiqueta,int *duracion,int &numEtiquetas);
void LecuraDeArchivoEtiqEnCanales(const char *NombArch,int *numCanalEtiqueta,
    char *letraCanalEtiqueta,int *codEtiquetasCanales,int &numEtiquetasEnCanales);
//funciones secundarias
int LeerDuracion(ifstream &arch);
void LeerFechaIncompleta(ifstream &arch);
void DescarteDeTexto(ifstream &arch,char delimitador);
#endif //TALLER_FUNCIONESAUXILIARES_H