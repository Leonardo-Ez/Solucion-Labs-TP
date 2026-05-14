cmake_minimum_required(VERSION 3.31)
project(L9_2025_1)

set(CMAKE_CXX_STANDARD 20)

add_executable(L9_2025_1 main.cpp
        Bibliotecas/FuncionesAuxiliares.cpp
        Bibliotecas/FuncionesAuxiliares.h
        Bibliotecas/Fecha.h
        Bibliotecas/TablaDeInfracciones.h
        Bibliotecas/InfraccionCometida.h
        Bibliotecas/EmpresasRegistradas.h)
