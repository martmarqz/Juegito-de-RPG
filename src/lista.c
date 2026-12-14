#include "lista.h"

/**
 * @brief Inicializa una lista enlazada vacía
 * 
 * @param lista Puntero a la estructura lista que se desea inicializar
 */
void crear_lista(Lista* lista)
{
    if (lista == NULL) 
    {
        return;
    }
    lista->head = NULL;
    lista->size = 0;
}

/**
 * @brief Inserta un ID único al final de la lista enlazada
 * 
 * @param lista Puntero a la Lista donde se inserta el elemento
 * @param id ID entero que se desea agregar
 * 
 * @return int 1 si el ID fue insertado correctamente, 0 si la lista es nula o el ID ya existía
 */
int insertar_id(Lista* lista, int id)
{
    if (lista == NULL || existe_el_id(lista, id)) 
    {
        return 0;
    }

    NodoLista* nuevo = (NodoLista*) malloc(sizeof(NodoLista));
    if (nuevo == NULL)
    {
        printf("Error: No hay memoria disponible\n");
        return 0;
    }
    nuevo->id = id;
    nuevo->nextNode = NULL;

    if (lista->head == NULL)
    {
        lista->head = nuevo;
    }
    else
    {
        NodoLista* actual = lista->head;
        while (actual->nextNode != NULL)
        {
            actual = actual->nextNode;
        }
        actual->nextNode = nuevo;
    }
    lista->size++;
    return 1;
}

/**
 * @brief Se asegura que un ID especifico se encuentra en la lista enlazada
 * 
 * @param lista Puntero a la Lista donde se hace la busqueda
 * @param id ID que se desea comprobar
 * @return int 1 si el ID existe en la lista, 0 si no se encuentra
 */
int existe_el_id(Lista* lista, int id)
{
    if (lista == NULL) 
    {
        return 0;
    }

    NodoLista* actual = lista->head;
    while (actual != NULL)
    {
        if (actual->id == id) return 1;
        actual = actual->nextNode;
    }
    return 0;
}

/**
 * @brief Elimina un nodo con un ID especifico de la lista
 * 
 * @param lista Puntero a la lista de la cual se quiere eliminar el elemento
 * @param id ID que se desea eliminar
 * 
 * @return int 1 si el ID fue encontrado y eliminado con éxito, 0 si la lista es nula o el ID no existe.
 */
int eliminar_id(Lista* lista, int id)
{
    if (lista == NULL) 
    {
        return 0;
    }

    NodoLista* anterior = NULL;
    NodoLista* actual = lista->head;
    while (actual != NULL && actual->id != id)
    {
        anterior = actual;
        actual = actual->nextNode;
    }
    if (actual == NULL)
    {
        return 0;
    }

    if (anterior == NULL)
    {
        lista->head = actual->nextNode;
    }
    else
    {
        anterior->nextNode = actual->nextNode;
    }

    free(actual);
    lista->size--;
    return 1;
}

/**
 * @brief Libera todos los nodos de una lista y la deja vacia
 * 
 * @param lista Puntero a la estructura lista que se desea destruir
 */
void destruir_lista(Lista* lista)
{
    if (lista == NULL) 
    {
        return;
    }

    NodoLista* actual = lista->head;
    while (actual != NULL)
    {
        NodoLista* siguiente = actual->nextNode;
        free(actual);
        actual = siguiente;
    }
    lista->head = NULL;
    lista->size = 0;
}