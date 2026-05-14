cmake_minimum_required(VERSION 3.31)
project(PreguntaL10Colas)

set(CMAKE_CXX_STANDARD 20)

add_executable(PreguntaL10Colas main.cpp
        Bibliotecas/FuncionesAuxiliares.cpp
        Bibliotecas/FuncionesAuxiliares.h
        Bibliotecas/Categoria.h
        Bibliotecas/Nodo.h
        Bibliotecas/Pila.h)
