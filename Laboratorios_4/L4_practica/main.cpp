#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#define MAX_CANALES 20
int main() {
    //apertura de Funciones
    ifstream archCanales("ArchivosDeDatos/CanalesFecha.txt",ios::in);
    if (not archCanales.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<" ArchivosDeDatos/CanalesFecha.txt"<<endl;
        exit(1);
    }
    ifstream archStreams("ArchivosDeDatos/Streams.txt",ios::in);
    if (not archStreams.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<" ArchivosDeDatos/CanalesFecha.txt"<<endl;
        exit(1);
    }
    //lariables principales
    //variables del archivo de Canales
    int numCodCanal[MAX_CANALES],
        nuevosSeguidores[MAX_CANALES],numCanales;
    char letraCos[MAX_CANALES];
    LeerArchivos(archCanales,numCodCanal,letraCos);

}