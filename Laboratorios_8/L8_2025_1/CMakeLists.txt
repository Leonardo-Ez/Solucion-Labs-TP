cmake_minimum_required(VERSION 3.31)
project(L8_2025_1)

set(CMAKE_CXX_STANDARD 20)

add_executable(L8_2025_1 main.cpp
        Bibliotecas/FuncionesAuxiliares.cpp
        Bibliotecas/FuncionesAuxiliares.h
        Bibliotecas/TablaDeInfracciones.h
        Bibliotecas/Fecha.h
        Bibliotecas/EmpresasRegistradas.h)
