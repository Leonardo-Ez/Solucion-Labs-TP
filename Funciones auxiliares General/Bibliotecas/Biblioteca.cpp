/*Nombre: Hector Leonardo Bonifacio Espinoza
 *Descripcion:Biblioteca de funciones generales del curso de TP, en este archivo se
 *guardaran todo lo visto en el curso a modo de repaso
 *Created by CompuCraft Lenovo i5 on 22/11/2025.
*/

#include <iomanip>
#include <iostream>
#include <fstream>
using namespace std;
#include <cstring>
#include "Biblioteca.h"
#include "Pila.h"
#include "Cola.h"
#define NO_ENCONTRADO -1
/*funciones de archivos: (ifstream/ofstream)*/

/*funcion de apertura de archivo de entrada,
 *parametros:
 * una "clase" del tipo ifstream y la direccion del archivo*/
void AbrirArchivoIfstream(ifstream &arch,const char *NombArch) {
 arch.open(NombArch,ios::in);
 if (!arch.is_open()) {
  cout<<"ERORR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
  exit(1);
 }
}

/*funcion de apertura de archivo de entrada,
 *parametros:
 * una "clase" del tipo ofstream y la direccion del archivo*/
void AbrirArchivoOfstream(ifstream &reporte,const char *NombArch) {
 reporte.open(NombArch,ios::out);
 if (!reporte.is_open()) {
  cout<<"ERORR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
  exit(1);
 }
}
/* funcion que reinicia el puntero del archivo al punto de inicio
 * (como si no se ubiera leido nada)
 * parametro:
 * una "clase" del tipo ifstream (archivo de entrada)
*/
void ReiniciarArchivo(ifstream &arch) {
 arch.clear();
 arch.seekg(0, ios::beg);
}

//funciones ImprimirLeer:
/*
 * funcion que lee una fecha y
 * la comprime/retorna a un entero de la forma aammdd
 *el formato de lectura es dd/mm/aa
*/
int LeerFecha(ifstream &arch) {
 int dd,mm,aa;
 char car;
 arch>>dd>>car>>mm>>car>>aa;
 return aa*10000+mm*100+dd;
}
/*funcion que lee una hora y la comprime/retorna
 *en segundos (como entero)
 *formato de la lectura hh:mm:ss
 */
int LeerHora(ifstream &arch) {
 int ss,mm,hh;
 char car;
 arch>>hh>>car>>mm>>car>>ss;
 return hh*3600+mm*60+ss;
}
/*funcion que imprime una fecha con el formato de
 * dd/mm/aa
 * parametros:
 * una clase de tipo ofstream y un entero en forma aammdd
 */
void ImprimirFecha(ofstream &reporte,int fecha) {
 int dd=0,mm=0,aa=0;
 DescomPrimirFecha(fecha,dd,mm,aa);
 reporte<<setw(2)<<setfill('0')<<dd<<'/';
 reporte<<setw(2)<<setfill('0')<<mm<<'/';
 reporte<<setw(4)<<setfill(' ')<<aa;
}
//funcion que retorna la fecha a su forma original
void DescomPrimirFecha(int fecha,int &dd,int &mm,int &aa) {
 aa=fecha/100;
 fecha=fecha%100;
 mm=fecha/60;
 fecha=fecha%60;
 dd=fecha;
}
/*funcion que imprime una hora en formato de
 *hh:mm:ss
 * parametros:
 * una clase del tipo ofstream y un entero en forma hhmmss
 */
void ImprimirHora(ofstream &reporte,int hora) {
 int hh,mm,ss;
 DescomprimirHora(hora,hh,mm,ss);
 reporte<<setw(2)<<setfill('0')<<hh<<':';
 reporte<<setw(2)<<setfill('0')<<mm<<':';
 reporte<<setw(2)<<setfill('0')<<ss<<setfill(' ');
}
//funcion que retorna la hora a su forma original
void  DescomprimirHora(int hora,int &hh,int &mm,int &ss) {
 hh=hora/3600;
 hora=hora%3600;
 mm=hora/60;
 hora=hora%60;
 ss=hora;
}
/*
 * funciones de arreglos:
 */
/*
 * funcion que busca un dato en un arreglo del tipo entero
 * parametros:
 * direccion del arreglo, el numero de datos que contiene el arreglo
 * y el dato a buscar
 */
int BusquedaArregloInt(const int *arr,int numDatos,int aBuscar) {
 for(int i=0;i<numDatos;i++) {
  if(arr[i]==aBuscar) return i;
 }
 return NO_ENCONTRADO;
}
/*
 * funcion que busca un dato en un arreglo del tipo char
 * parametros:
 * direccion del arreglo de tipo char, el numero de datos que contiene el arreglo
 * y el dato a buscar
 */
int BusquedaArregloChar(const char *arr,int numDatos,char aBuscar) {
 for(int i=0;i<numDatos;i++) {
  if(arr[i]==aBuscar) return i;
 }
 return NO_ENCONTRADO;
}
//busqueda Binaria en tipo int:
//funcion que busca un dato en el arreglo del tipo int
/*
 * parametros:
 * direccion del arreglo del tipo int(el arreglo debe estar ordenado de forma ascendente)
 * un dato a buscar del tipo int y el numero de datos que contiene el arreglo
 */
int BusquedaBinariaArregloInt(const int *arr,int numDatos,int aBuscar) {
 int puntoMedio,limiteInf=0,limiteSup=numDatos-1;
 while(true) {
  if (limiteSup<limiteInf) break;
  puntoMedio=(limiteInf+limiteSup)/2;
 if (arr[puntoMedio]==aBuscar) return puntoMedio;
 if (arr[puntoMedio]<aBuscar) limiteInf=puntoMedio+1;
  else limiteSup=puntoMedio-1;
 }
 return NO_ENCONTRADO;
}
//funcion que recibe un dato he inserta de forma ordenada cada dato ingresante
/*
 * parametros:
 * el arreglo al que se le va a introducir los datos
 * el nuevo dato a ingresar y el numero de datos
 */
void InsertarOrdenadoInt(int*arr,int &numDatos,int dato) {
 int i=numDatos-1;
 while(i>=0 and arr[i]>dato) {
  arr[i+1]=arr[i];
  i--;
 }
 arr[i+1]=dato;
 numDatos++;
}
/*
 * funcion que ordena todos los arreglos con la
 */
void OrdenarArreglo(int *arr1,double *arr2,int numDatos) {
 for(int i=0;i<numDatos-1;i++) {
  for(int j=i+1;j<numDatos;j++) {
   if (arr1[i]<arr1[j]) {
    IntercambiarInt(arr1[i],arr1[j]);
    IntercambiarDouble(arr2[i],arr2[j]);
   }
  }
 }
}

void IntercambiarInt(int &dato1,int &dato2) {
 int aux=dato1;
 dato1=dato2;
 dato2=aux;
}
void IntercambiarDouble(double &dato1,double &dato2) {
 double aux=dato1;
 dato1=dato2;
 dato2=aux;
}

//estructuas autoreferenciadas:

//listas:
void InsertarNuevoNodo(struct Nodo *&lista,struct Dato nuevoDato) {
 struct Nodo *nuevoNodo;
 nuevoNodo=new struct Nodo;
 nuevoNodo->dato=nuevoDato;
 //insertar al inicio de la lista
 //lista->[C-*p]->[B-*p]->[A-*p]->nullptr
 nuevoNodo=lista; //[nuevoDato-*p]->[C-*p]->[B-*p]->[A-*p]->nullptr
 lista=nuevoNodo;//lista->[nuevoDato-*p]->[C-*p]->[B-*p]->[A-*p]->nullptr
}
void InsertarOrdenadoListas(struct Nodo *&lista,struct Dato nuevoDato) {
 struct Nodo *nuevo,*aux=lista,*anterior=nullptr;
 nuevo=new struct Nodo;
 nuevo->dato=nuevoDato;
 while (aux) {
  if (aux->dato.letra<nuevo->dato.letra) break;//posicion en la que se va a colocar el nuevo dato
  anterior=aux;
  aux=aux->siguiente;
 }
 //nuevo siempre va apuntar al puntero auxiliar
 nuevo->siguiente=aux;
 //verificamos que anterior no siga en nullptr
 if (anterior) anterior->siguiente=nuevo;
 else lista=nuevo;//si anterior está en nullptr, significa que estamos al inicio
}

void EliminarNodo(struct Nodo *&lista,struct Dato condicion) {
 struct Nodo *aux=lista,*anterior=nullptr,*borrar=nullptr;
 while(aux) {
 borrar=nullptr;
  if (aux->dato.letra<condicion.letra) {//esta es la condicion de borrado del nodo, puede ser cualquier cosa
   if (anterior) {
    anterior->siguiente=aux->siguiente;
   }
   else {
    lista=aux->siguiente;
   }
   borrar=aux;
  }
  else {
   anterior=aux;
  }
  aux=aux->siguiente;
  delete borrar;
 }
}

void AtenderListas(struct Nodo *lista) {
 struct Nodo *aux=lista;
 while(aux) {
  ProcesarNodo(aux);
  aux=aux->siguiente;
 }
}

//pilas: LIFO(last in, first out)
void InicializarPila(struct Pila &pila) {
 pila.cima=nullptr;
}
void InsertarNodoPila(struct Pila &pila,struct Dato nuevoDato) {
 struct Nodo *nuevoNodo;
 nuevoNodo=new struct Nodo;
 nuevoNodo->dato=nuevoDato;
//insertar a la pila:
 //cima->[C-*p]->[B-*p]->[A-*p]->nullptr
 nuevoNodo=pila.cima;
 //[nuevoDato-*p]->[C-*p]->[B-*p]->[A-*p]->nullptr
 pila.cima=nuevoNodo;
 //cima->[nuevoDato-*p]->[C-*p]->[B-*p]->[A-*p]->nullptr
}
void AtenderPila(struct Pila &pila) {
 while(pila.cima) {
  //hacemos lo que sea con aux, ya sea imprimir datos o verificar algo
  ProcesarNodo(pila.cima);
  //accedemos al siguiente nodo
  pila.cima=pila.cima->siguiente;
  //para este punto ya hemos perdido el puntero a los anteriores nodos
 }
}
//colas: FIFO(first in, first out)
void InicializarCola(struct Cola &cola) {
 cola.inicio=nullptr;
 cola.final=nullptr;
}
void InsertarNodoCola(struct Cola &cola,struct Dato nuevoDato) {
 struct Nodo *nuevoNodo;
 nuevoNodo=new struct Nodo;
 nuevoNodo->dato=nuevoDato;
 if (cola.inicio==nullptr) {//caso en el que está vacío
 //inicio->nullptr   final->nullptr
  cola.inicio=nuevoNodo;
  nuevoNodo->siguiente=nullptr;
  cola.final=nuevoNodo;
//inicio->[A-*p]->nullptr
 }
 else {//caso en que la cola contiene algo
 //inicio->[A-*p]->[B-*p]->[C-*p]->nullptr(final está en el nodo de C)
 //insertamos al final de la cola
  nuevoNodo->siguiente=cola.final->siguiente;
  //(inicio está en A) [A-*p]->[B-*p]->[C-*p]->nullptr(final está en el nodo C)   [nuevoDato-*p]->nullptr
  cola.final->siguiente=nuevoNodo;
  //(inicio está en A) [A-*p]->[B-*p]->[C-*p]->[nuevoDato-*p]->nullptr (final está en nuevoDato)
 }
}
void AtenderCola(struct Cola &cola) {
 while (cola.inicio!=cola.final) {
  //hacemos lo que sea con  el nodo (imprimir)
  ProcesarNodo(cola.inicio);
  //pasamos al siguiente
  cola.inicio=cola.inicio->siguiente;//aquí perdemos el puntero a  los anteriores nodos
 }
 //tenemos que atender el final: (pues la iteracion rompe en cuanto llegamos a "final")
}

//funcion auxiliar de pilas:
void ProcesarNodo(struct Nodo *pt);
