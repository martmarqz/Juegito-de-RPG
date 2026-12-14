#include "abb.h"

/**
 * @brief Inicializa el arbol
 * 
 * @param arbol se le da el puntero del arbol
 */
void crear_abb(ABB* arbol)
{
    if (arbol == NULL) 
    {
        return;
    }
    arbol->root = NULL;
    arbol->size = 0;
}

/**
 * @brief Reserva memoria y crea un nodo para el arbol
 * 
 * @param habitacion Puntero a la habitacion que que guardara el nodo
 * @return NodoABB* Devuelve puntero al nodo nuevo
 */
NodoABB* crear_nodo_abb(Habitacion* habitacion)
{
    NodoABB* nuevo = (NodoABB*) malloc(sizeof(NodoABB));
    if (nuevo == NULL)
    {
        printf("Error Fatal: No hay espacio en la memoria\n");
        return NULL;
    }
    nuevo->room = habitacion;
    nuevo->left = NULL;
    nuevo->right = NULL;
    return nuevo;
}

/**
 * @brief Inserta una habitacion en el arbol ordenado por ID
 * 
 * @param arbol Puntero al abb donde se hace la insercion
 * @param habitacion Puntero a la habitacion que se va a agregar
 * @return int Devuelve un 1 si se realiza y 0 si el ID ya existia o hubo un error
 */
int insertar_abb(ABB* arbol, Habitacion* habitacion)
{
    if (arbol == NULL || habitacion == NULL) 
    {
        return 0;
    }

    NodoABB** actual = &arbol->root;
    while (*actual != NULL)
    {
        int id_actual = (*actual)->room->id;
        if (habitacion->id == id_actual) 
        {
            return 0;
        }
        if (habitacion->id < id_actual)
        {
            actual = &(*actual)->left;
        }
        else
        {
            actual = &(*actual)->right;
        }
    }

    *actual = crear_nodo_abb(habitacion);
    if (*actual == NULL) 
    {
        return 0;
    }
    arbol->size++;
    return 1;
}

/**
 * @brief Busca una habitacion en el arbol por su ID
 * 
 * @param arbol Puntero al abb donde se hace la busqueda
 * @param id ID de la habitacion
 * @return Habitacion* Puntero a la habitacion encontrada o NULL si no existe
 */
Habitacion* buscar_abb(ABB* arbol, int id)
{
    if (arbol == NULL) 
    {
        return NULL;
    }

    NodoABB* actual = arbol->root;
    while (actual != NULL)
    {
        if (id == actual->room->id) 
        {
            return actual->room;
        }
        if (id < actual->room->id)
        {
            actual = actual->left;
        }
        else
        {
            actual = actual->right;
        }
    }
    return NULL;
}

/**
 * @brief Elimina una habitacion segun ID
 * 
 * @param arbol Puntero al abb del cual se eliminara 
 * @param id ID de lanhabitacion a eliminar 
 * @return int 1 si la habitacion se elimina y 0 si el ID no existe
 */
int eliminar_abb(ABB* arbol, int id)
{
    if (arbol == NULL) 
    {
        return 0;
    }

    NodoABB** enlace = &arbol->root;
    while (*enlace != NULL && (*enlace)->room->id != id)
    {
        if (id < (*enlace)->room->id)
        {
            enlace = &(*enlace)->left;
        }
        else
        {
            enlace = &(*enlace)->right;
        }
    }
    if (*enlace == NULL)
    {
        return 0;
    }

    NodoABB* nodo = *enlace;
    Habitacion* a_borrar = nodo->room;

    if (nodo->left != NULL && nodo->right != NULL)
    {
        NodoABB** enlace_sucesor = &nodo->right;
        while ((*enlace_sucesor)->left != NULL)
        {
            enlace_sucesor = &(*enlace_sucesor)->left;
        }

        NodoABB* sucesor = *enlace_sucesor;
        nodo->room = sucesor->room;
        *enlace_sucesor = sucesor->right;
        free(sucesor);
    }
    else
    {
        if (nodo->left != NULL)
        {
            *enlace = nodo->left;
        }
        else
        {
            *enlace = nodo->right;
        }
        free(nodo);
    }

    free(a_borrar);
    arbol->size--;
    return 1;
}

/**
 * @brief Recorre e imprime loss nodos del arbol en forma inorder
 * 
 * @param nodo Puntero al nodo actual desde donde inicia el recorrido
 */
void inorden_abb(NodoABB* nodo)
{
    if (nodo == NULL) 
    {
        return;
    }
    inorden_abb(nodo->left);
    printf(" - %s (ID %d)\n", nodo->room->name, nodo->room->id);
    inorden_abb(nodo->right);
}

/**
 * @brief Recorre e imprime los nodos del arbol en forma preorder
 * 
 * @param nodo 
 */
void preorden_abb(NodoABB* nodo)
{
    if (nodo == NULL) 
    {
        return;
    }
    printf(" - %s (ID %d)\n", nodo->room->name, nodo->room->id);
    preorden_abb(nodo->left);
    preorden_abb(nodo->right);
}

/**
 * @brief Recorre e imprime los nodos del arbol en forma preorder
 * 
 * @param nodo 
 */
void postorden_abb(NodoABB* nodo)
{
    if (nodo == NULL) 
    {
        return;
    }
    postorden_abb(nodo->left);
    postorden_abb(nodo->right);
    printf(" - %s (ID %d)\n", nodo->room->name, nodo->room->id);
}

/**
 * @brief Libera la memoria de nodos 
 * 
 * @param nodo Puntero al nodo raiz 
 */
void destruir_nodos(NodoABB* nodo)
{
    if (nodo == NULL) 
    {
        return;
    }
    destruir_nodos(nodo->left);
    destruir_nodos(nodo->right);
    free(nodo->room);
    free(nodo);
}

/**
 * @brief Destruye todo el arbol
 * 
 * @param arbol Puntero al arbol que se va a destruir
*/
void destruir_abb(ABB* arbol)
{
    if (arbol == NULL) 
    {
        return;
    }
    destruir_nodos(arbol->root);
    crear_abb(arbol);
}