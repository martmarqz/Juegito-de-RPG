#ifndef CARGADOR_H
#define CARGADOR_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#include "habitacion.h"
#include "abb.h"
#include "grafo.h"
#include "lista.h"

#define MAX_LINEA 1024
#define NUM_CAMPOS 8

//=============== STRUCTS ===============

typedef struct Secreta
{
    Habitacion* habitacion;
    Lista vecinas;
    struct Secreta* nextSecret;
}Secreta;

typedef struct listasecretas
{
    Secreta* head;
    int size;
}ListaSecretas;

//=============== FUNCIONES ===============

void crear_lista_secretas(ListaSecretas* lista);
Secreta* buscar_secreta(ListaSecretas* lista, int id);
void destruir_lista_secretas(ListaSecretas* lista);
int cargar_mazmorra(char* ruta, Grafo* grafo, ABB* arbol, ListaSecretas* secretas, int* id_inicio);

#endif