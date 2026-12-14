#include "grafo.h"

/**
 * @brief Inicializa un grafo vacio
 * 
 * @param grafo Puntero a la estructura grafo que se desea inicializar
 */
void crear_grafo(Grafo* grafo)
{
    if (grafo == NULL) 
    {
        return;
    }
    grafo->head = NULL;
    grafo->size = 0;
}

/**
 * @brief Busca un vertice en el grafo a partir de su ID
 * 
 * @param grafo Puntero al grafo donde se hace la búsqueda
 * @param id ID del vertice que se desea encontrar
 * 
 * @return Vertice* Puntero al vertice encontrado
 */
Vertice* buscar_vertice(Grafo* grafo, int id)
{
    if (grafo == NULL) 
    {
        return NULL;
    }

    Vertice* actual = grafo->head;
    while (actual != NULL)
    {
        if (actual->id == id) 
        {
            return actual;
        }
        actual = actual->nextVertex;
    }
    return NULL;
}

/**
 * @brief Agrega un nuevo vertice al grafo si su ID no existe
 * 
 * @param grafo Puntero al grafo al cual se agrega el vertice
 * @param id ID del nuevo vertice
 * 
 * @return int 1 si el vértice fue agregado con éxito
 */
int agregar_vertice(Grafo* grafo, int id)
{
    if (grafo == NULL) 
    {
        return 0;
    }
    if (buscar_vertice(grafo, id) != NULL) 
    {
        return 0;
    }

    Vertice* nuevo = (Vertice*) malloc(sizeof(Vertice));
    if (nuevo == NULL)
    {
        printf("Error Fatal: No hay espacio en la memoria\n");
        return 0;
    }
    nuevo->id = id;
    crear_lista(&nuevo->vecinas);
    nuevo->nextVertex = grafo->head;
    grafo->head = nuevo;
    grafo->size++;
    return 1;
}

/**
 * @brief Crea una arista no dirigida entre dos vertices del grafo
 * 
 * @param grafo Puntero al grafo donde se agrega la conexion
 * @param id1 ID del primer vertice
 * @param id2 ID del segundo vertice.
 * 
 * @return int 1 si la arista fue creada con éxito
 */
int agregar_arista(Grafo* grafo, int id1, int id2)
{
    if (id1 == id2) 
    {
        return 0;
    }

    Vertice* v1 = buscar_vertice(grafo, id1);
    Vertice* v2 = buscar_vertice(grafo, id2);
    if (v1 == NULL || v2 == NULL) 
    {
        return 0;
    }

    if (existe_el_id(&v1->vecinas, id2)) 
    {
        return 0;
    }

    if (!insertar_id(&v1->vecinas, id2)) 
    {
        return 0;
    }
    if (!insertar_id(&v2->vecinas, id1))
    {
        eliminar_id(&v1->vecinas, id2);
        return 0;
    }
    return 1;
}

/**
 * @brief Elimina la arista no dirigida entre dos vertices del grafo
 * 
 * @param grafo Puntero al grafo donde se elimina la conexiOn
 * @param id1 ID del primer vertice
 * @param id2 ID del segundo vertice
 * 
 * @return int 1 si la arista existía y fue eliminada
 */
int eliminar_arista(Grafo* grafo, int id1, int id2)
{
    Vertice* v1 = buscar_vertice(grafo, id1);
    Vertice* v2 = buscar_vertice(grafo, id2);
    if (v1 == NULL || v2 == NULL) 
    {
        return 0;
    }

    int borrado = eliminar_id(&v1->vecinas, id2);
    eliminar_id(&v2->vecinas, id1);
    return borrado;
}

/**
 * @brief Elimina un vertice del grafo junto con todas sus aristas
 * 
 * @param grafo Puntero al grafo del cual se elimina el vertice
 * @param id ID del vertice que se desea eliminar
 * 
 * @return int 1 si el vértice fue eliminado con éxito
 */
int eliminar_vertice(Grafo* grafo, int id)
{
    if (grafo == NULL) 
    {
        return 0;
    }

    Vertice* anterior = NULL;
    Vertice* actual = grafo->head;
    while (actual != NULL && actual->id != id)
    {
        anterior = actual;
        actual = actual->nextVertex;
    }
    if (actual == NULL) 
    {
        return 0;
    }

    NodoLista* vecina = actual->vecinas.head;
    while (vecina != NULL)
    {
        Vertice* v = buscar_vertice(grafo, vecina->id);
        if (v != NULL)
        {
            eliminar_id(&v->vecinas, id);
        }
        vecina = vecina->nextNode;
    }

    if (anterior == NULL)
    {
        grafo->head = actual->nextVertex;
    }
    else
    {
        anterior->nextVertex = actual->nextVertex;
    }

    destruir_lista(&actual->vecinas);
    free(actual);
    grafo->size--;
    return 1;
}

/**
 * @brief Obtiene la lista de habitaciones vecinas de un vertice del grafo
 * 
 * @param grafo Puntero al grafo donde se hace la consulta
 * @param id ID del vertice de las conexiones se desean
 * 
 * @return Lista* Puntero a la lista de IDs vecinos
 */
Lista* obtener_vecinas(Grafo* grafo, int id)
{
    Vertice* v = buscar_vertice(grafo, id);
    if (v == NULL) 
    {
        return NULL;
    }
    return &v->vecinas;
}

/**
 * @brief Libera toda la memoria de un grafo y la deja vacia
 * 
 * @param grafo Puntero a la estructura grafo que se va a eliminar
 */
void destruir_grafo(Grafo* grafo)
{
    if (grafo == NULL) 
    {
        return;
    }

    Vertice* actual = grafo->head;
    while (actual != NULL)
    {
        Vertice* siguiente = actual->nextVertex;
        destruir_lista(&actual->vecinas);
        free(actual);
        actual = siguiente;
    }
    grafo->head = NULL;
    grafo->size = 0;
}