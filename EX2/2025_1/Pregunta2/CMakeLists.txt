cmake_minimum_required(VERSION 3.31)
project(Pregunta2)

set(CMAKE_CXX_STANDARD 20)

add_executable(Pregunta2 main.cpp
        Biblioteca/FuncionesAuxiliares.cpp
        Biblioteca/FuncionesAuxiliares.h
        Biblioteca/Infraccion.h
        Biblioteca/Nodo.h
        Biblioteca/Lista.h)
