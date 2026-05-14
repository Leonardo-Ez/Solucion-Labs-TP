//
// Created by CompuCraft Lenovo i5 on 28/11/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include <cstring>
#include "Nodo.h"
#include "FuncionesAuxiliares.h"
#include "Palabra.h"
#define INTERLINEADO 20
//funciones auxiliares:
void LeerDatosArchivoLexicon(const char *NombArch,
        struct Nodo *&listaLexicon) {
        //apertura de archivo:
        ifstream arch(NombArch,ios::in);
        if (!arch.is_open()) {
                cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
                exit(1);
        }
        //variables secundarias:
        struct Palabra nuevoDato;
        int polaridad;
        char palabra[20];
        while (true) {
                //lectura de variables:
                arch.getline(palabra,20,',');
                if (arch.eof()) break;
                arch>>polaridad;
                arch.get();
                //insertar en la lista:
                nuevoDato.polaridad=polaridad;
                strcpy(nuevoDato.texto, palabra);
                InsertarLista(listaLexicon,nuevoDato);
        }
}

void VerificarLectura(const char *NombArch,
        struct Nodo *listaLexicon) {
        //apertura de archivos:
        ofstream reporte(NombArch,ios::out);
        if (!reporte.is_open()) {
                cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
                exit(1);
        }
        struct Nodo *aux=listaLexicon;
        while (aux) {
                reporte<<setw(INTERLINEADO)<<aux->dato.texto
                <<setw(INTERLINEADO/2)<<aux->dato.polaridad<<endl;
                aux=aux->siguiente;
        }
}
//funciones Secundarias:

void InsertarLista(struct Nodo *&listaLexicon,
        struct Palabra nuevoDato) {
        struct Nodo *nuevoNodo;
        nuevoNodo=new struct Nodo;
        nuevoNodo->dato=nuevoDato;
        nuevoNodo->siguiente=listaLexicon;
        listaLexicon=nuevoNodo;
}
