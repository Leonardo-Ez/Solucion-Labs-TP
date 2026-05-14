cmake_minimum_required(VERSION 4.0)
project(Taller)

set(CMAKE_CXX_STANDARD 20)

add_executable(Taller main.cpp
        Bibliotecas/FuncionesAuxiliares.cpp
        Bibliotecas/FuncionesAuxiliares.h)
