#include "habitacion.h"

/**
 * @brief Crea e inicializa una nueva habitacion
 * 
 * @param id ID de la habitacion
 * @param name Nombre de la habitacion
 * @param description Descripcion de la habitacion
 * @param types tipo de habitacion
 * @param treasure Nombre o descripción del tesoro presente
 * @param enemys Nombre del enemigo presente en la sala
 * 
 * @return Habitacion* Puntero a la habitación creada
 */
Habitacion* crear_habitacion(int id, char* name, char* description, TipoHabitacion types, char* treasure, char* enemys)
{
    Habitacion* nueva = (Habitacion*) malloc(sizeof(Habitacion));
    if (nueva == NULL)
    {
        printf("Error fatal: No hay memoria disponible\n");
        return NULL;
    }

    nueva->id = id;
    nueva->types = types;

    strncpy(nueva->name, name, sizeof(nueva->name) - 1);
    nueva->name[sizeof(nueva->name) - 1] = '\0';

    strncpy(nueva->description, description, sizeof(nueva->description) - 1);
    nueva->description[sizeof(nueva->description) - 1] = '\0';

    strncpy(nueva->treasure, treasure, sizeof(nueva->treasure) - 1);
    nueva->treasure[sizeof(nueva->treasure) - 1] = '\0';

    strncpy(nueva->enemys, enemys, sizeof(nueva->enemys) - 1);
    nueva->enemys[sizeof(nueva->enemys) - 1] = '\0';

    return nueva;
}

/**
 * @brief Imprime en consola los detalles completos de una habitación.
 * 
 * @param h Puntero a la estructura habitacion que se desea mostrar.
 */
void imprimir_habitacion(Habitacion* h)
{
    if(h == NULL)
    {
        printf("Error fatal: Habitacion no encontrada");
        return;
    }

    printf("%s (ID %d)\n", h->name, h->id);
    printf("Descripcion: %s\n", h->description);
    printf("Tipo: %s\n", tipo_a_texto(h->types));

    if (strcmp(h->treasure, "-") == 0) 
    {
        printf("Tesoro: Ninguno\n");
    } 
    else 
    {
        printf("Tesoro: %s\n", h->treasure);
    }

    if (strcmp(h->enemys, "-") == 0) 
    {
        printf("Enemigo: Ninguno\n");
    } 
    else 
    {
        printf("Enemigo: %s\n", h->enemys);
    }
}

/**
 * @brief Convierte texto al valor correspondiente del enum
 * 
 * @param texto Texto que representa el tipo de habitacion
 * 
 * @return TipoHabitacion Constante del enumerado correspondiente
 */
TipoHabitacion texto_a_tipo(char* texto)
{
    if (strcmp(texto, "INICIO") == 0) 
    {
        return START;
    }
    else if (strcmp(texto, "COMBATE") == 0)
    {
        return COMBAT;
    }
    else if (strcmp(texto, "TESORO") == 0)
    {
        return TREASURE;
    }
    else if (strcmp(texto, "SECRETO") == 0)
    {
        return SECRET;
    }
    else if (strcmp(texto, "VACIO") == 0)
    {
        return EMPTY;
    }
    else if (strcmp(texto, "FIN") == 0)
    {
        return END;
    }

    return INVALID;
}
