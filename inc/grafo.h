#ifndef GRAFO_H
#define GRAFO_H

#include<stdio.h>
#include<stdlib.h>
#include "lista.h"

//=============== STRUCTS ===============

typedef struct Vertice
{
    int id;
    Lista vecinas;
    struct Vertice* nextVertex;
}Vertice;

typedef struct grafo
{
    Vertice* head;
    int size;
}Grafo;

//=============== FUNCIONES ===============

void crear_grafo(Grafo* grafo);
Vertice* buscar_vertice(Grafo* grafo, int id);
int agregar_vertice(Grafo* grafo, int id);
int agregar_arista(Grafo* grafo, int id1, int id2);
int eliminar_arista(Grafo* grafo, int id1, int id2);
int eliminar_vertice(Grafo* grafo, int id);
Lista* obtener_vecinas(Grafo* grafo, int id);
void destruir_grafo(Grafo* grafo);

#endif