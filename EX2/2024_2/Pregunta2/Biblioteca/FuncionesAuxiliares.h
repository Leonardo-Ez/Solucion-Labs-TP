//
// Created by CompuCraft Lenovo i5 on 28/11/2025.
//

#ifndef FUNCIONESAUXILIARES_H
#define FUNCIONESAUXILIARES_H
//funciones auxiliares:
void LeerDatosArchivoLexicon(const char *NombArch,
        struct Nodo *&listaLexicon);
void VerificarLectura(const char *NombArch,
        struct Nodo *listaLexicon);
//funciones Secundarias:
void InsertarLista(struct Nodo *&listaLexicon,
        struct Palabra nuevoDato);
#endif //FUNCIONESAUXILIARES_H
