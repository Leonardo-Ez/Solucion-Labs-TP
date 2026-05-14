cmake_minimum_required(VERSION 3.31)
project(Tokenizar)

set(CMAKE_CXX_STANDARD 20)

add_executable(Tokenizar main.cpp
        FuncionesAuxiliares.cpp
        FuncionesAuxiliares.h
        Nodo.h
        Palabra.h)
