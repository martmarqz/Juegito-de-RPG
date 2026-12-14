#ifndef COLA_H
#define COLA_H

#include<stdio.h>
#include<stdlib.h>

//=============== STRUCTS ===============

typedef struct Nodocola
{
    int id;
    struct Nodocola* nextNode;
}NodoCola;

typedef struct cola
{
    NodoCola* front;
    NodoCola* back;
    int size;
}Cola;

//=============== FUNCIONES ===============

void crear_cola(Cola* cola);
int encolar(Cola* cola, int id);
int desencolar(Cola* cola, int* id);
int cola_vacia(Cola* cola);
void destruir_cola(Cola* cola);

#endif