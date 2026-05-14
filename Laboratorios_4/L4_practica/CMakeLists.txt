cmake_minimum_required(VERSION 4.0)
project(L4_practica)

set(CMAKE_CXX_STANDARD 20)

add_executable(L4_practica main.cpp
        Bibliotecas/FuncionesAuxiliares.cpp
        Bibliotecas/FuncionesAuxiliares.h)
