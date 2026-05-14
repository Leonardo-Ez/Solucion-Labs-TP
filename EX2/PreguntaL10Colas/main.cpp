/*
 * Nombres: Bonifacio Espinoza Hector Leonardo
 * Codigo: 20232259
 * Descripcion: Programa que procesa archivos de datos bajo la estructura de datos autoreferenciaas:"Pilas"
 * este programa emite reportes de prueba y un reporte final ""
 */
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include <cstring>
#include "Bibliotecas/FuncionesAuxiliares.h"
#include "Bibliotecas/Pila.h"
int main() {
    struct Pila pila;
    InicializarPila(pila);
    LeerDatosArchivoCategorias("ArchivosDeDatos/Categorias.csv",
        pila);
    VerificarLectua("ArchivosDeReporte/ReporteDePruebaCategorias.txt",
        pila,1);
    LeerDatosArchivoReproducciones("",
        pila);

    return 0;
}