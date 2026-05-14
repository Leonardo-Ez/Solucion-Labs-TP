//
// Created by CompuCraft Lenovo i5 on 09/11/2025.
//

#ifndef FUNCIONESAUXILIARES_H
#define FUNCIONESAUXILIARES_H
//funciones Principales
void LeerDatosCalificaciones(const char*NombArch,
        struct Alumno *arrAlumnos,int &numAlumnos);
void LeerDatosAlumnos(const char*NombArch,
        struct Alumno *arrAlumnos,int numAlumnos);
void LeerDatosFacultades(const char*NombArch,
        struct Alumno *arrAlumnos,int numAlumnos);
void ImprimirReporte(const char*NombArch,
        struct Alumno *arrAlumnos,int numAlumnos);
//funciones Secundarias
void verificarMayor(int &posMayor,double &mayorCreditos,
        int i,struct Alumno *arrAlumnos);
void ImprimirNVecesCar(ofstream &reporte,char car,int size);
void AgregarNombreFacultades(struct Alumno *arrAlumnos,
        int numAlumnos, char *codFacultad, char *nombre);
void ModificarNombre(char *nombre);
int BusquedaInt(struct Alumno *arrAlumnos,int numAlumnos,int codigoAlumno);
#endif //FUNCIONESAUXILIARES_H
