#ifndef HABITACION_H
#define HABITACION_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>

//=============== ENUM ===============

typedef enum tipo
{
    START=0,
    COMBAT,
    TREASURE,
    SECRET,
    EMPTY,
    INVALID,
    END
}TipoHabitacion;

//=============== STRUCTS ===============

typedef struct habitacion
{
    int id;
    char name[50];
    char enemys[50];
    char description[500];
    char treasure[50];
    TipoHabitacion types;
}Habitacion;

//=============== FUNCIONES ===============

Habitacion* crear_habitacion(int id, char* name, char* description, TipoHabitacion types, char* treasure, char* enemys);
void imprimir_habitacion(Habitacion* h);
TipoHabitacion texto_a_tipo(char* texto);
char* tipo_a_texto(TipoHabitacion tipo);

#endif