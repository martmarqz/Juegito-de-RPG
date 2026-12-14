#include "recorrido.h"

//=============== AUXILIARES ===============

/**
 * @brief Agarra los ID de los vertices y los guarda en un arreglo
 * 
 * @param grafo Puntero al grafo de donde se obtiene el ID
 * @param ids Arreglo donde se guardan los ID
 */
void ids_del_grafo(Grafo* grafo, int ids[])
{
    int i;
    Vertice* v;

    if (grafo == NULL)
    {
        return;
    }

    i = 0;
    v = grafo->head;
    while (v != NULL)
    {
        ids[i] = v->id;
        i++;
        v = v->nextVertex;
    }
}

/**
 * @brief Obtiene el indice correspondiente a un ID dentro del arreglo.
 * 
 * @param ids Arreglo de enteros con los IDs de los vertices.
 * @param n Cantidad de elementos en el arreglo.
 * @param id ID numérico que se desea encontrar.
 * 
 * @return int indice del ID en el arreglo, -1 si no se encuentra.
 */
int indice_id(int ids[], int n, int id)
{
    int i;
    for (i = 0; i < n; i++)
    {
        if (ids[i] == id)
        {
            return i;
        }
    }
    return -1;
}

/**
 * @brief Ejecuta un recorrido a lo ancho desde un vertice origen
 * 
 * @param grafo Puntero al grafo sobre el cual se realizará el recorrido
 * @param ids Arreglo que ubica cada indice con el ID de un vertice del grafo
 * @param n Cantidad total de vertices en el grafo
 * @param origen ID del vertice desde donde inicia el recorrido
 * @param distancia Arreglo de salida donde se guardará la distancia min. desde el origen
 * @param padre Arreglo de salida donde se guardará el ID del vertice anterior en el camino más corto
 * 
 * @return int 1 si el recorrido se completo con éxito, 0 si el origen no existe
 */
int bfs_base(Grafo* grafo, int ids[], int n, int origen, int distancia[], int padre[])
{
    int i, actual, pos_actual, pos_vecina, pos_origen;
    Lista* vecinas;
    NodoLista* vecina;
    Cola cola;

    for (i = 0; i < n; i++)
    {
        distancia[i] = -1;
        padre[i] = -1;
    }

    pos_origen = indice_id(ids, n, origen);
    if (pos_origen == -1)
    {
        return 0;
    }

    crear_cola(&cola);
    distancia[pos_origen] = 0;
    if (!encolar(&cola, origen))
    {
        return 0;
    }

    while (desencolar(&cola, &actual))
    {
        pos_actual = indice_id(ids, n, actual);
        vecinas = obtener_vecinas(grafo, actual);
        vecina = vecinas->head;

        while (vecina != NULL)
        {
            pos_vecina = indice_id(ids, n, vecina->id);

            if (pos_vecina != -1 && distancia[pos_vecina] == -1)
            {
                distancia[pos_vecina] = distancia[pos_actual] + 1;
                padre[pos_vecina] = actual;
                if (!encolar(&cola, vecina->id))
                {
                    destruir_cola(&cola);
                    return 0;
                }
            }
            vecina = vecina->nextNode;
        }
    }

    destruir_cola(&cola);
    return 1;
}

/**
 * @brief Recorrido a profundidad desde un vertice
 * 
 * @param grafo Puntero al grafo en el que se realiza el recorrido.
 * @param id Identificador del vertice en el que se esta actualmente.
 * @param resultado Puntero a la lista donde se guardan los ID's en el orden en que son visitados.
 */
void dfs_visitar(Grafo* grafo, int id, Lista* resultado)
{
    Lista* vecinas;
    NodoLista* vecina;

    insertar_id(resultado, id);

    vecinas = obtener_vecinas(grafo, id);
    if (vecinas == NULL)
    {
        return;
    }

    vecina = vecinas->head;
    while (vecina != NULL)
    {
        if (!existe_el_id(resultado, vecina->id))
        {
            dfs_visitar(grafo, vecina->id, resultado);
        }
        vecina = vecina->nextNode;
    }
}

//=============== RECORRIDOS ===============

/**
 * @brief Calcula y reconstruye la ruta más corta entre dos vertices usando BFS
 * 
 * @param grafo Puntero al grafo sobre el cual se busca la ruta
 * @param origen ID del vertice de inicio
 * @param destino ID del vertice de llegada
 * @param ruta Puntero a una lista inicializada donde se insertaran los ID's del camino en orden
 * 
 * @return int Cantidad min de aristas entre origen y destino, -1 si no existe ruta o hay un error
 */
int bfs_ruta(Grafo* grafo, int origen, int destino, Lista* ruta)
{
    int n, i, largo, actual, pos_destino;

    if (grafo == NULL || grafo->size == 0 || ruta == NULL)
    {
        return -1;
    }

    n = grafo->size;
    int ids[n];
    int distancia[n];
    int padre[n];
    int camino[n];

    ids_del_grafo(grafo, ids);
    if (!bfs_base(grafo, ids, n, origen, distancia, padre))
    {
        return -1;
    }

    pos_destino = indice_id(ids, n, destino);
    if (pos_destino == -1 || distancia[pos_destino] == -1)
    {
        return -1;
    }

    largo = 0;
    actual = destino;
    while (actual != -1)
    {
        camino[largo] = actual;
        largo++;
        actual = padre[indice_id(ids, n, actual)];
    }

    for (i = largo - 1; i >= 0; i--)
    {
        insertar_id(ruta, camino[i]);
    }

    return distancia[pos_destino];
}

/**
 * @brief Encuentra todos los vertices situados exactamente a k aristas de distancia del origen
 * 
 * @param grafo Puntero al grafo donde se realiza la busqueda
 * @param origen ID del vertice de inicio
 * @param k Distancia exacta que se desea consultar
 * @param resultado Puntero a una lista inicializada donde se guardan los ID's encontrados
 * 
 * @return int Cantidad de vertices encontrados a distancia k, -1 si los parámetros son inválidos
 */
int bfs_a_k_pasillos(Grafo* grafo, int origen, int k, Lista* resultado)
{
    int n = grafo -> size, i, actual, pos_actual, pos_vecina, pos_origen, ids[n], distancia[n];
    Lista* vecinas;
    NodoLista* vecina;
    Cola cola;

    if (grafo == NULL || grafo->size == 0 || resultado == NULL || k < 0)
    {
        return -1;
    }

    n = grafo->size;

    ids_del_grafo(grafo, ids);
    for (i = 0; i < n; i++)
    {
        distancia[i] = -1;
    }

    pos_origen = indice_id(ids, n, origen);
    if (pos_origen == -1)
    {
        return -1;
    }
    distancia[pos_origen] = 0;
    if (k == 0)
    {
        insertar_id(resultado, origen);
        return 1;
    }

    crear_cola(&cola);
    encolar(&cola, origen);

    while (desencolar(&cola, &actual))
    {
        pos_actual = indice_id(ids, n, actual);
        vecinas = obtener_vecinas(grafo, actual);
        vecina = vecinas->head;

        while (vecina != NULL)
        {
            pos_vecina = indice_id(ids, n, vecina->id);
            if (pos_vecina != -1 && distancia[pos_vecina] == -1)
            {
                distancia[pos_vecina] = distancia[pos_actual] + 1;

                if (distancia[pos_vecina] == k)
                {
                    insertar_id(resultado, vecina->id);
                }
                else
                {
                    encolar(&cola, vecina->id);
                }
            }
            vecina = vecina->nextNode;
        }
    }

    destruir_cola(&cola);
    return resultado->size;
}

/**
 * @brief Obtiene todos los vertices alcanzables desde un vertice origen mediante DFS
 * 
 * @param grafo Puntero al grafo sobre el cual se realiza el recorrido
 * @param origen ID del vertice desde donde inicia la busqueda
 * @param resultado Puntero a una lista inicializada donde se guardan los ID's alcanzables
 * 
 * @return int Cantidad total de vertices alcanzables
 */
int dfs_alcanzables(Grafo* grafo, int origen, Lista* resultado)
{
    if (grafo == NULL || resultado == NULL || buscar_vertice(grafo, origen) == NULL)
    {
        return -1;
    }

    dfs_visitar(grafo, origen, resultado);
    return resultado->size;
}
