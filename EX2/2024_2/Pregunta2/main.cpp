/*
 * Nombres:Bonifacio Espinoza Hector Leonardo
 * Codigo: 20232259
 * Descripcion: Programa que lee datos de archivos y los coloca en una lista
 */
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include <cstring>
#include "Biblioteca/FuncionesAuxiliares.h"
#include "Biblioteca/Nodo.h"
int main() {
    struct Nodo *listaLexicon=nullptr;
    LeerDatosArchivoLexicon("ArchivosDeDatos/lexicon.csv",
        listaLexicon);
    VerificarLectura("ArchivosDeReporte/PruebaDeLexicon.txt",
        listaLexicon);
    return 0;
}