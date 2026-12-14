#ifndef ABB_H
#define ABB_H

#include<stdio.h>
#include<stdlib.h>
#include "habitacion.h"

//=============== STRUCTS ===============

typedef struct Nodoabb
{
    Habitacion* room;
    struct Nodoabb* left;
    struct Nodoabb* right;
}NodoABB;

typedef struct abb
{
    NodoABB* root;
    int size;
}ABB;

//=============== FUNCIONES ===============

void crear_abb(ABB* arbol);
int insertar_abb(ABB* arbol, Habitacion* habitacion);
Habitacion* buscar_abb(ABB* arbol, int id);
int eliminar_abb(ABB* arbol, int id);
void inorden_abb(NodoABB* nodo);
void preorden_abb(NodoABB* nodo);
void postorden_abb(NodoABB* nodo);
void destruir_abb(ABB* arbol);

#endif