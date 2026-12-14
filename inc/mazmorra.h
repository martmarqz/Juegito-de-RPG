#ifndef MAZMORRA_H
#define MAZMORRA_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "habitacion.h"
#include "abb.h"
#include "grafo.h"
#include "lista.h"
#include "cargador.h"
#include "personaje.h"

//=============== STRUCTS ===============

typedef struct mazmorra
{
    Grafo grafo;
    ABB arbol;
    ListaSecretas secretas;
    Lista quemadas;
    Personaje personaje;
}Mazmorra;

//=============== FUNCIONES ===============

int iniciar_mazmorra(Mazmorra* mazmorra, char* ruta);
int buscar_pasadizos(Mazmorra* mazmorra);
int quemar_habitacion(Mazmorra* mazmorra, int id);
void destruir_mazmorra(Mazmorra* mazmorra);

#endif