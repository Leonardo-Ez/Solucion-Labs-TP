//
// Created by CompuCraft Lenovo i5 on 10/11/2025.
//

#ifndef FUNCIONESAUXILIARES_H
#define FUNCIONESAUXILIARES_H
//funciones Principales:
void LeerDatosArchivoInfracciones(const char *NombArch,
        struct TablaDeInfracciones *arrTablaDeInfracciones,
        int &numInfracciones);
void LeerDatosArchivoEmpresas(const char *NombArch,
        struct EmpresasRegistradas *arrEmpresasRegistradas,
        int &numEmpresas);
void LeerDatosArchivoPlacas(const char *NombArch,
        struct EmpresasRegistradas *arrEmpresasRegistradas,
        int numEmpresas);
void LeerDatosArchivoInfraccionesCometidas(const char *NombArch,
        struct TablaDeInfracciones *arrTablaDeInfracciones,
        int numInfracciones,struct EmpresasRegistradas *arrEmpresasRegistradas,
        int numEmpresas);
void OrdenarTablaInfracciones(struct TablaDeInfracciones *arrTablaDeInfracciones,
        int numInfracciones);
void ImprimirReporte(const char *NombArch,
        struct EmpresasRegistradas *arrEmpresasRegistradas,
        int numEmpresas,struct TablaDeInfracciones *arrTablaDeInfracciones,
        int numInfracciones);
void ImprimirNVecesCar(ofstream &reporte,char car,int size);
//funciones Secundarias
void ImprimirFecha(ofstream &reporte,struct Fecha fecha);
void IntercambiarInfraccion(struct TablaDeInfracciones &TablaDeInfracciones1,
        struct TablaDeInfracciones &TablaDeInfracciones2);
void convertirMayusculas(char *aux);
void IntercambiarEmpresa(struct EmpresasRegistradas &EmpresaRegistrada1,
        struct EmpresasRegistradas &EmpresaRegistrada2);
void OrdenarEmpresasRegistradas(struct EmpresasRegistradas *arrEmpresasRegistradas,
        int numEmpresas);
void EvaluarReciente(struct Fecha &fechaDePago,
                                int fecha,int dd,int aa,int mm);
int BusquedaInfraccion(struct TablaDeInfracciones *arrTablaDeInfracciones,
        int numInfracciones,char *codInfrac);
void EvaluarMasAntiguo(struct Fecha &fechaDeInfraccion,
        int fecha,int dd,int mm,int aa);
int BusquedaPlaca(struct EmpresasRegistradas *arrEmpresasRegistradas,
        int numEmpresas,char *placa);
int ComprimirFecha(int dd,int mm,int aa);
int BusquedaInt(struct EmpresasRegistradas *arrEmpresasRegistradas,
        int numEmpresas,int dni);
char *LeerCadenaExacta(ifstream &arch,char delimitador);

#endif //FUNCIONESAUXILIARES_H
