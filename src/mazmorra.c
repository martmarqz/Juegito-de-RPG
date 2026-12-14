#include "mazmorra.h"

/**
 * @brief Inicializa la mazmorra y carga el mapa desde un archivo
 * 
 * @param mazmorra Puntero a la estructura Mazmorra que se inicializa
 * @param ruta Puntero de texto al archivo del mapa
 * 
 * @return int 1 si la mazmorra se inicializo y cargo correctamente
 */
int iniciar_mazmorra(Mazmorra* mazmorra, char* ruta)
{
    int id_inicio;
    if (mazmorra == NULL) 
    {
        return 0;
    }

    crear_grafo(&mazmorra->grafo);
    crear_abb(&mazmorra->arbol);
    crear_lista_secretas(&mazmorra->secretas);
    crear_lista(&mazmorra->quemadas);

    if (!cargar_mazmorra(ruta, &mazmorra->grafo, &mazmorra->arbol, &mazmorra->secretas, &id_inicio))
    {
        destruir_grafo(&mazmorra->grafo);
        destruir_abb(&mazmorra->arbol);
        destruir_lista_secretas(&mazmorra->secretas);
        destruir_lista(&mazmorra->quemadas);
        return 0;
    }

    crear_personaje(&mazmorra->personaje, id_inicio);
    return 1;
}

/**
 * @brief Revela una habitación secreta, la agrega al árbol y al grafo de la mazmorra
 * 
 * @param mazmorra Puntero a la estructura mazmorra donde se muestra la sala
 * @param secreta Puntero a la estructura secreta que contiene la habitacion y sus conexiones pendientes
 * 
 * @return int 1 si la habitacion secreta fue revelada e integrada con exito
 */
int revelar_secreta(Mazmorra* mazmorra, Secreta* secreta)
{
    Habitacion* habitacion = secreta->habitacion;

    if (!insertar_abb(&mazmorra->arbol, habitacion)) 
    {
        return 0;
    }
    if (!agregar_vertice(&mazmorra->grafo, habitacion->id))
    {
        eliminar_abb(&mazmorra->arbol, habitacion->id);
        secreta->habitacion = NULL;
        return 0;
    }

    printf("¡Descubriste %s (ID %d)!\n", habitacion->name, habitacion->id);

    NodoLista* vecina = secreta->vecinas.head;
    while (vecina != NULL)
    {
        if (buscar_vertice(&mazmorra->grafo, vecina->id) != NULL)
        {
            if (agregar_arista(&mazmorra->grafo, vecina->id, habitacion->id))
            {
                printf("Nuevo pasillo: %d <-> %d\n", vecina->id, habitacion->id);
            }
        }
        vecina = vecina->nextNode;
    }
    return 1;
}

/**
 * @brief Busca y revela habitaciones secretas vecinas a la ubicacion actual del personaje
 * 
 * @param mazmorra Puntero a la estructura mazmorra donde se hace la búsqueda
 * 
 * @return int Cantidad de habitaciones secretas descubiertas y reveladas
 */
int buscar_pasadizos(Mazmorra* mazmorra)
{
    if (mazmorra == NULL) 
    {
        return 0;
    }

    int id_actual = mazmorra->personaje.id_actual;
    int descubiertas = 0;

    printf("Golpeas los muros...\n");

    Secreta* anterior = NULL;
    Secreta* actual = mazmorra->secretas.head;
    while (actual != NULL)
    {
        Secreta* siguiente = actual->nextSecret;

        if (existe_el_id(&actual->vecinas, id_actual))
        {
            if (revelar_secreta(mazmorra, actual))
            {
                descubiertas++;
            }
            else if (actual->habitacion != NULL)
            {
                free(actual->habitacion); 
            }
            if (anterior == NULL)
            {
                mazmorra->secretas.head = siguiente;
            }
            else
            {
                anterior->nextSecret = siguiente;
            }
            destruir_lista(&actual->vecinas);
            free(actual);
            mazmorra->secretas.size--;
        }
        else
        {
            anterior = actual;
        }
        actual = siguiente;
    }

    if (descubiertas == 0)
    {
        printf("No encontraste ningún pasadizo.\n");
    }
    return descubiertas;
}

/**
 * @brief Destruye una habitación vecina, eliminándola del grafo y del ABB
 * 
 * @param mazmorra Puntero a la estructura mazmorra donde se ejecuta la accion
 * @param id ID de la habitación vecina que se va a quemar
 * @return int 1 si la habitación fue destruida con éxito
 */
int quemar_habitacion(Mazmorra* mazmorra, int id)
{
    if (mazmorra == NULL) 
    {
        return 0;
    }

    Lista* vecinas_actual = obtener_vecinas(&mazmorra->grafo, mazmorra->personaje.id_actual);
    if (vecinas_actual == NULL || !existe_el_id(vecinas_actual, id))
    {
        printf("Solo puedes quemar habitaciones vecinas de tu posición actual.\n");
        return 0;
    }

    Habitacion* habitacion = buscar_abb(&mazmorra->arbol, id);
    if (habitacion == NULL) 
    {
        return 0;
    }

    if (habitacion->types == START)
    {
        printf("No puedes quemar la habitación de inicio.\n");
        return 0;
    }

    printf("%s (ID %d) fue reducida a cenizas.\n", habitacion->name, id);
    printf("Pasillos destruidos: ");
    NodoLista* vecina = obtener_vecinas(&mazmorra->grafo, id)->head;
    while (vecina != NULL)
    {
        printf("%d <-> %d", id, vecina->id);
        if (vecina->nextNode != NULL)
        {
            printf(", ");
        }
        vecina = vecina->nextNode;
    }
    printf("\n");

    eliminar_vertice(&mazmorra->grafo, id);
    eliminar_abb(&mazmorra->arbol, id);
    insertar_id(&mazmorra->quemadas, id);
    return 1;
}

/**
 * @brief Libera toda la memoria relacionada a la mazmorra
 * 
 * @param mazmorra Puntero a la estructura mazmorra que se desea eliminar
 */
void destruir_mazmorra(Mazmorra* mazmorra)
{
    if (mazmorra == NULL) 
    {
        return;
    }
    destruir_grafo(&mazmorra->grafo);
    destruir_abb(&mazmorra->arbol);
    destruir_lista_secretas(&mazmorra->secretas);
    destruir_lista(&mazmorra->quemadas);
    destruir_personaje(&mazmorra->personaje);
}