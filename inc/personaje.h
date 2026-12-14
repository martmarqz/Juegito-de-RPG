#ifndef PERSONAJE_H
#define PERSONAJE_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "habitacion.h"
#include "grafo.h"
#include "abb.h"
#include "lista.h"

//=============== STRUCTS ===============

typedef struct personaje
{
    int id_actual;
    Lista visitadas;
}Personaje;

//=============== FUNCIONES ===============

void crear_personaje(Personaje* personaje, int id_inicio);
int mover_a_vecina(Personaje* personaje, Grafo* grafo, ABB* arbol, int id_destino);
void entrar_habitacion(Personaje* personaje, ABB* arbol, int id_destino);
void encuentro_enemigo(Habitacion* habitacion);
void mostrar_visitadas(Personaje* personaje);
void destruir_personaje(Personaje* personaje);

#endif