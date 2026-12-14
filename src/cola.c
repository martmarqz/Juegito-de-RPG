#include "cola.h"

/**
 * @brief Inicializa una cola vacía
 * 
 * @param cola Puntero a la estructura cola que se desea iniciar
 */
void crear_cola(Cola* cola)
{
    if (cola == NULL) 
    {
        return;
    }
    cola->front = NULL;
    cola->back = NULL;
    cola->size = 0;
}

/**
 * @brief Inserta un nuevo ID al final de la cola
 * 
 * @param cola Puntero a la Cola donde se agregará el elemento
 * @param id ID que se desea encolar
 * 
 * @return int 1 si el elemento fue encolado con éxito
 */
int encolar(Cola* cola, int id)
{
    if (cola == NULL) 
    {
        return 0;
    }

    NodoCola* nuevo = (NodoCola*) malloc(sizeof(NodoCola));
    if (nuevo == NULL)
    {
        printf("Error: No hay memoria disponible\n");
        return 0;
    }
    nuevo->id = id;
    nuevo->nextNode = NULL;

    if (cola->back == NULL)
    {
        cola->front = nuevo;
    }
    else
    {
        cola->back->nextNode = nuevo;
    }

    cola->back = nuevo;
    cola->size++;
    return 1;
}

/**
 * @brief Saca y elimina el primer elemento de la cola
 * 
 * @param cola Puntero a la cola de la cual se saca el elemento
 * @param id Puntero de salida donde se guarda el ID sacado
 * @return int 1 si se desencoló un elemento con éxito
 */
int desencolar(Cola* cola, int* id)
{
    if (cola == NULL || cola->front == NULL) 
    {
        return 0;
    }

    NodoCola* primero = cola->front;
    if (id != NULL) 
    {
        *id = primero->id;
    }

    cola->front = primero->nextNode;
    if (cola->front == NULL)
    {
        cola->back = NULL;
    }

    free(primero);
    cola->size--;
    return 1;
}

/**
 * @brief Verifica si una cola está vacía o no está inicializada
 * 
 * @param cola Puntero a la estructura cola que se desea verificar
 * 
 * @return int 1 si la cola está vacía o es nula, 0 si contiene al menos un elemento
 */
int cola_vacia(Cola* cola)
{
    return cola == NULL || cola->front == NULL;
}

/**
 * @brief Vacía la cola y libera toda la memoria
 * 
 * @param cola Puntero a la estructura cola que se va a eliminar
 */
void destruir_cola(Cola* cola)
{
    int basura;
    while (desencolar(cola, &basura));
}