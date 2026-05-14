#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include <iomanip>
#include "FuncionesAuxiliares.h"
#include "Nodo.h"
int main() {
    struct Nodo *inicio=nullptr;
    LeerPolaridades("ArchivosDeDatos/lexicon2.csv",inicio);
    LeerArchivoTextos("ArchivosDeDatos/HarryPotterPhilosopherStone.csv",
        inicio);
}