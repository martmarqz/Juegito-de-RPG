#include "personaje.h"

/**
 * @brief Inicia al personaje, lo pone en una habitacion y crea su historial
 * 
 * @param personaje Puntero a la estructura personaje que se desea inicializar
 * @param id_inicio ID unico de la habitacion donde comienza el personaje
 */
void crear_personaje(Personaje* personaje, int id_inicio)
{
    if (personaje == NULL) 
    {
        return;
    }
    personaje->id_actual = id_inicio;
    crear_lista(&personaje->visitadas);
    insertar_id(&personaje->visitadas, id_inicio);
}

/**
 * @brief Mueve al personaje a una habitacion destino y activa los eventos
 * 
 * @param personaje Puntero al personaje que se va a desplazar
 * @param arbol Puntero al ABB que almacena la estructura habitacion
 * @param id_destino Identificador único de la habitación a la que se mueve el personaje
 */
void entrar_habitacion(Personaje* personaje, ABB* arbol, int id_destino)
{
    Habitacion* destino = buscar_abb(arbol, id_destino);
    if (personaje == NULL || destino == NULL) 
    {
        return;
    }

    personaje->id_actual = id_destino;
    insertar_id(&personaje->visitadas, id_destino);

    printf("Ahora estás en: %s (ID %d)\n", destino->name, destino->id);
    encuentro_enemigo(destino);
}

/**
 * @brief Mueve al personaje hacia una habitación
 * 
 * @param personaje Puntero al personaje para desplazarse
 * @param grafo Puntero al grafo que representa las conexiones entre habitaciones
 * @param arbol Puntero al ABB donde se guardan los datos de cada habitacion
 * @param id_destino ID de la habitación vecina a la que se quiere ir
 * 
 * @return int 1 si el movimiento se realizó con éxito, 0 si el personaje es nulo no es vecino.
 */
int mover_a_vecina(Personaje* personaje, Grafo* grafo, ABB* arbol, int id_destino)
{
    if (personaje == NULL) 
    {
        return 0;
    }

    Lista* vecinas = obtener_vecinas(grafo, personaje->id_actual);
    if (vecinas == NULL || !existe_el_id(vecinas, id_destino))
    {
        printf("La habitación %d no es vecina de tu posición actual.\n", id_destino);
        return 0;
    }

    entrar_habitacion(personaje, arbol, id_destino);
    return 1;
}

/**
 * @brief Maneja la interaccion del enemigo y el personaje
 * 
 * @param habitacion Puntero a la estructura habitacion donde se verifica si hay enemigos
 */
void encuentro_enemigo(Habitacion* habitacion)
{
    int opcion = 0;
    if (habitacion == NULL) 
    {
        return;
    }
    if (strcmp(habitacion->enemys, "-") == 0) 
    {
        return;
    }

    printf("Un %s te bloquea el paso!\n", habitacion->enemys);

    while (opcion != 1 && opcion != 2)
    {
        printf("1. Combatir 2. Escapar\n> ");
        char entrada[32];
        if (fgets(entrada, sizeof(entrada), stdin) == NULL) 
        {
            return;
        }
        opcion = atoi(entrada);
        if (opcion != 1 && opcion != 2)
        {
            printf("Opción no válida.\n");
        }
    }

    if (opcion == 1)
    {
        printf("El combate no está implementado. Esquivas al %s.\n", habitacion->enemys);
    }
    else
    {
        printf("Esquivas al %s sin combatir.\n", habitacion->enemys);
    }
}

/**
 * @brief Muestra la secuencia de habitaciones visitadas por el personaje
 * 
 * @param personaje Puntero al personaje para ver el historial de visitas
 */
void mostrar_visitadas(Personaje* personaje)
{
    if (personaje == NULL) 
    {
        return;
    }

    printf("Habitaciones visitadas: ");
    NodoLista* actual = personaje->visitadas.head;
    while (actual != NULL)
    {
        printf("%d", actual->id);
        if (actual->nextNode != NULL)
        {
            printf(", ");
        }
        actual = actual->nextNode;
    }
    printf("\n");
}

/**
 * @brief Libera todo lo asociado al personaje
 * 
 * @param personaje Puntero a la estructura personaje para liberar recursos
 */
void destruir_personaje(Personaje* personaje)
{
    if (personaje == NULL) 
    {
        return;
    }
    destruir_lista(&personaje->visitadas);
}