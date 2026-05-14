cmake_minimum_required(VERSION 3.31)
project(Funciones_auxiliares_General)

set(CMAKE_CXX_STANDARD 20)

add_executable(Funciones_auxiliares_General main.cpp
        Bibliotecas/Biblioteca.cpp
        Bibliotecas/Biblioteca.h
        Bibliotecas/Dato.h
        Bibliotecas/Nodo.h
        Bibliotecas/Pila.h
        Bibliotecas/Cola.h
)
