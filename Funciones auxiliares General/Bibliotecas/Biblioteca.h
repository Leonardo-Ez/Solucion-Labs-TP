//
// Created by CompuCraft Lenovo i5 on 22/11/2025.
//

#ifndef BIBLIOTECA_H
#define BIBLIOTECA_H

/*funciones de archivos: (ifstream/ofstream)*/
void AbrirArchivoIfstream(ifstream &arch,const char *NombArch);
void AbrirArchivoOfstream(ifstream &reporte,const char *NombArch);
void ReiniciarArchivo(ifstream &arch);
//funciones ImprimirLeer:
int LeerFecha(ifstream &arch);
int LeerHora(ifstream &arch);
void ImprimirFecha(ofstream &reporte,int fecha);
void DescomPrimirFecha(int fecha,int &dd,int &mm,int &aa);
void ImprimirHora(ofstream &reporte,int hora);
void  DescomprimirHora(int hora,int &hh,int &mm,int &ss);
//funciones de arreglos:
int BusquedaArregloInt(const int *arr,int numDatos,int aBuscar);
int BusquedaArregloChar(const char *arr,int numDatos,char aBuscar);
int BusquedaBinariaArregloInt(const int *arr,int numDatos,int aBuscar);
void InsertarOrdenadoInt(int*arr,int &numDatos,int dato);
void IntercambiarInt(int &dato1,int &dato2);
void IntercambiarDouble(double &dato1,double &dato2);
//estructuras Autoreferenciadas:
void InsertarNuevoNodo(struct Nodo *&lista,struct Dato nuevoDato);
void InsertarOrdenadoListas(struct Lista *&lista,struct Dato nuevoDato);
void EliminarNodo(struct Nodo *&lista,struct Dato condicion);
void InicializarPila(struct Pila &pila);
void InsertarNodoPila(struct Pila &pila,struct Dato nuevoDato);
void AtenderPila(struct Pila &pila);
void InicializarCola(struct Cola &cola);
void InsertarNodoCola(struct Cola &cola,struct Dato nuevoDato);
void AtenderCola(struct Cola &cola);
//funcion auxiliar de listas:
void ProcesarNodo(struct Nodo *pt);
#endif //BIBLIOTECA_H
