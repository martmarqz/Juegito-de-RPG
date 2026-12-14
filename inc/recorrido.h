#ifndef RECORRIDOS_H
#define RECORRIDOS_H

#include<stdio.h>
#include<stdlib.h>
#include "grafo.h"
#include "lista.h"
#include "cola.h"

//=============== FUNCIONES ===============

void ids_del_grafo(Grafo* grafo, int ids[]);
int indice_id(int ids[], int n, int id);
int bfs_ruta(Grafo* grafo, int origen, int destino, Lista* ruta);
int bfs_a_k_pasillos(Grafo* grafo, int origen, int k, Lista* resultado);
int dfs_alcanzables(Grafo* grafo, int origen, Lista* resultado);

#endif