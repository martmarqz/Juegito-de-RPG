#ifndef LISTA_H
#define LISTA_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>

//=============== STRUCTS ===============

typedef struct Nodolista
{
    int id;
    struct Nodolista* nextNode;
}NodoLista;

typedef struct lista
{
    NodoLista* head;
    int size;
}Lista;

//=============== FUNCIONES ===============

void crear_lista(Lista* lista);
int insertar_id(Lista* lista, int id);
int existe_el_id(Lista* lista, int id);
int eliminar_id(Lista* lista, int id);
void destruir_lista(Lista* lista);

#endif