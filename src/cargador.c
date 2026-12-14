#include "cargador.h"

//=============== LISTA DE SECRETAS ===============

/**
 * @brief Inicializa una lista de habitaciones secretas
 * 
 * @param lista Puntero a la estructura lista secretas que se desea iniciar
 */
void crear_lista_secretas(ListaSecretas* lista)
{
    if (lista == NULL) 
    {
        return;
    }
    lista->head = NULL;
    lista->size = 0;
}

/**
 * @brief Busca una habitación secreta por su ID dentro de una lista de secretas
 * 
 * @param lista Puntero a la estructura lista secretas donde se hace la busqueda
 * @param id ID de la habitacion secreta que se quiere encontrar
 * 
 * @return Secreta* Puntero al nodo secreta encontrado
 */
Secreta* buscar_secreta(ListaSecretas* lista, int id)
{
    if (lista == NULL) 
    {
        return NULL;
    }

    Secreta* actual = lista->head;
    while (actual != NULL)
    {
        if (actual->habitacion->id == id) 
        {
            return actual;
        }
        actual = actual->nextSecret;
    }
    return NULL;
}

/**
 * @brief Libera toda la memoria de una lista de habitaciones secretas
 * 
 * @param lista Puntero a la estructura lista secretas que se desea eliminar
 */
void destruir_lista_secretas(ListaSecretas* lista)
{
    if (lista == NULL) 
    {
        return;
    }

    Secreta* actual = lista->head;
    while (actual != NULL)
    {
        Secreta* siguiente = actual->nextSecret;
        free(actual->habitacion);
        destruir_lista(&actual->vecinas);
        free(actual);
        actual = siguiente;
    }
    crear_lista_secretas(lista);
}

/**
 * @brief Crea un nodo de habitacion secreta y lo pone al inicio de la lista
 * 
 * @param lista Puntero a la estructura lista secretas donde se agrega la sala secreta
 * @param habitacion Puntero a la estructura habitacion antes creada que permanece oculta
 * 
 * @return int 1 si la habitación secreta se agregó correctamente
 */
int agregar_secreta(ListaSecretas* lista, Habitacion* habitacion)
{
    Secreta* nueva = (Secreta*) malloc(sizeof(Secreta));
    if (nueva == NULL)
    {
        printf("Error Fatal: No hay espacio en la memoria\n");
        return 0;
    }
    nueva->habitacion = habitacion;
    crear_lista(&nueva->vecinas);
    nueva->nextSecret = lista->head;
    lista->head = nueva;
    lista->size++;
    return 1;
}

//=============== FUNCIONES AUXILIARES ===============

/**
 * @brief Elimina los caracteres de salto de linea al final de un texto
 * 
 * @param linea Puntero a la cadena de caracteres terminada en nulo que se modificará
 */
void limpiar_fin_linea(char* linea)
{
    size_t largo = strlen(linea);
    while (largo > 0 && (linea[largo - 1] == '\n' || linea[largo - 1] == '\r'))
    {
        linea[largo - 1] = '\0';
        largo--;
    }
}

/**
 * @brief Identifica si una linea del archivo de mapa está vacia o es un comentario
 * 
 * @param linea Puntero al texto anteriormente limpiada de saltos de linea
 * 
 * @return int 1 si la linea está vacia
 */
int linea_ignorable(char* linea)
{
    while (*linea == ' ' || *linea == '\t')
    {
        linea++;
    }
    if (*linea == '\0' || *linea == '#') 
    {
        return 1;
    }
    return 0;
}

/**
 * @brief Corta un texto, edita el texto original en lugar de guardar los trozos por separado
 * 
 * @param linea Cadena de texto que se modifica
 * @param campos Listado de al menos NUM_CAMPOS posiciones donde se guarda la pocision de cada fragmento separado
 * 
 * @return int Cantidad total de campos separados por '|' detectados en la linea
 */
int separar_campos(char* linea, char* campos[])
{
    int cantidad = 0, es_fin;
    char* inicio = linea;
    char* p = linea;

    while (1)
    {
        if (*p == '|' || *p == '\0')
        {
            es_fin = (*p == '\0');
            if (cantidad < NUM_CAMPOS)
            {
                campos[cantidad] = inicio;
            }
            cantidad++;
            *p = '\0';
            if (es_fin) 
            {
                break;
            }
            inicio = p + 1;
        }
        p++;
    }
    return cantidad;
}

/**
 * @brief Convierte de forma segura cada texto en un num entero
 * 
 * @param texto Cadena de texto terminada en nulo que contiene el número a convertir
 * @param valor Puntero de salida donde se guarda el entero convertido
 * 
 * @return int 1 si toda la cadena se convirtió válidamente a entero
 */
int convertir_entero(char* texto, int* valor)
{
    if (texto == NULL || texto[0] == '\0') 
    {
        return 0;
    }

    char* fin;
    long numero = strtol(texto, &fin, 10);
    if (*fin != '\0') 
    {
        return 0;
    }

    *valor = (int) numero;
    return 1;
}

/**
 * @brief Convierte una descripcion en un valor numerico
 * 
 * @param texto texto terminado en nulo con el nombre del tipo de habitacion
 * @param tipo Puntero de salida donde se guarda el tipo
 * 
 * @return int 1 si la cadena coincide con un tipo valido
 */
int convertir_tipo(char* texto, TipoHabitacion* tipo)
{
    if (strcmp(texto, "INICIO") == 0)
    {
        *tipo = START;
    }
    else if (strcmp(texto, "NORMAL") == 0)
    {
        *tipo = EMPTY;
    }
    else if (strcmp(texto, "TESORO") == 0)
    {
        *tipo = TREASURE;
    }
    else if (strcmp(texto, "JEFE") == 0)
    {
        *tipo = END;
    }
    else if (strcmp(texto, "COMBATE") == 0)
    {
        *tipo = COMBAT;
    }
    else if (strcmp(texto, "VACIA") == 0)
    {
        *tipo = EMPTY;
    }
    else if (strcmp(texto, "SECRETA") == 0)
    {
        *tipo = SECRET;
    }
    else
    {
        return 0;
    }
    return 1;
}
//=============== PASADAS ===============

/**
 * @brief Lee inicialmente el archivo mapa para verificar y registrar las habitaciones
 * 
 * @param archivo Puntero al archivo abierto con la definición del mapa
 * @param grafo Puntero al Grafo donde se agregaN los vertices de las habitaciones visibles
 * @param arbol Puntero al ABB donde se guardan las habitaciones visibles
 * @param secretas Puntero a lista secretas donde se van a ir las habitaciones ocultas
 * @param aceptadas Puntero a lista donde se registraran los num de linea validos
 * @param id_inicio Puntero de salida donde se guardara el ID de la habitacion de inicio
 * 
 * @return int Cantidad de habitaciones de tipo inicio encontradas en el archivo.
 */
int primera_pasada(FILE* archivo, Grafo* grafo, ABB* arbol, ListaSecretas* secretas, Lista* aceptadas, int* id_inicio)
{
    char linea[MAX_LINEA];
    char* campos[NUM_CAMPOS];
    int numero_linea = 0, cantidad_inicio = 0, cantidad, id, es_secreta, largo, fin_de_linea;

    while (fgets(linea, sizeof(linea), archivo) != NULL)
    {
        numero_linea++;
        largo = strlen(linea);
        if (linea[largo - 1] != '\n' && largo == MAX_LINEA - 1)
        {
            printf("Error Fatal en la linea %d: la linea es demasiado larga.\n", numero_linea);
            fin_de_linea = 0;
            while (fin_de_linea == 0 && fgets(linea, sizeof(linea), archivo) != NULL)
            {
                largo = strlen(linea);
                if (linea[largo - 1] == '\n')
                {
                    fin_de_linea = 1;
                }
            }
            continue;
        }

        limpiar_fin_linea(linea);
        if (linea_ignorable(linea)) 
        {
            continue;
        }

        cantidad = separar_campos(linea, campos);
        if (cantidad != NUM_CAMPOS)
        {
            printf("Error en la linea %d: se esperaban %d campos y hay %d.\n", numero_linea, NUM_CAMPOS, cantidad);
            continue;
        }

        if (!convertir_entero(campos[0], &id))
        {
            printf("Error en la linea %d: el ID '%s' no es numerico.\n", numero_linea, campos[0]);
            continue;
        }

        if (buscar_abb(arbol, id) != NULL || buscar_secreta(secretas, id) != NULL)
        {
            printf("Error Fatal en la linea %d: el ID %d esta duplicado\n", numero_linea, id);
            continue;
        }

        TipoHabitacion tipo;
        if (!convertir_tipo(campos[3], &tipo))
        {
            printf("Error Fatal en la línea %d: el tipo %s no es valido.\n", numero_linea, campos[3]);
            continue;
        }

        if (strcmp(campos[6], "S") == 0)
        {
            es_secreta = 1;
        }
        else if (strcmp(campos[6], "N") == 0)
        {
            es_secreta = 0;
        }
        else
        {
            printf("Error Fatal en la línea %d: el campo oculta %s no es valido\n", numero_linea, campos[6]);
            continue;
        }

        Habitacion* habitacion = crear_habitacion(id, campos[1], campos[2], tipo, campos[4], campos[5]);
        if (habitacion == NULL) 
        {
            continue;
        }

        if (es_secreta)
        {
            if (!agregar_secreta(secretas, habitacion))
            {
                free(habitacion);
                continue;
            }
        }
        else
        {
            if (!insertar_abb(arbol, habitacion))
            {
                free(habitacion);
                continue;
            }
            if (!agregar_vertice(grafo, id))
            {
                eliminar_abb(arbol, id);
                continue;
            }
            if (tipo == START)
            {
                cantidad_inicio++;
                *id_inicio = id;
            }
        }
        insertar_id(aceptadas, numero_linea);
    }
    return cantidad_inicio;
}

/**
 * @brief Realiza la segunda pasada sobre el archivo de mapa para hacer las conexiones entre habitaciones
 * 
 * @param archivo Puntero al archivo de mapa posicionado al inicio
 * @param grafo Puntero al grafo donde se agregan las aristas entre habitaciones visibles
 * @param secretas Puntero a lista secretas donde se registran las vecinas pendientes de las salas ocultas
 * @param aceptadas Puntero a lista con los num de linea aprobados antes
 */
void segunda_pasada(FILE* archivo, Grafo* grafo, ListaSecretas* secretas, Lista* aceptadas)
{
    char linea[MAX_LINEA];
    char* campos[NUM_CAMPOS];
    int numero_linea = 0, id_vecina, es_secreta, id, largo, fin_de_linea;

    while (fgets(linea, sizeof(linea), archivo) != NULL)
    {
        numero_linea++;
        largo = strlen(linea);
        if (linea[largo - 1] != '\n' && largo == MAX_LINEA - 1)
        {
            fin_de_linea = 0;
            while (fin_de_linea == 0 && fgets(linea, sizeof(linea), archivo) != NULL)
            {
                largo = strlen(linea);
                if (linea[largo - 1] == '\n')
                {
                    fin_de_linea = 1;
                }
            }
            continue;
        }

        if (!existe_el_id(aceptadas, numero_linea)) 
        {
            continue;
        }

        limpiar_fin_linea(linea);
        separar_campos(linea, campos);

        convertir_entero(campos[0], &id);
        es_secreta = (strcmp(campos[6], "S") == 0);
        Secreta* secreta = NULL;
        if (es_secreta)
        {
            secreta = buscar_secreta(secretas, id);
        }

        if (strcmp(campos[7], "-") == 0) 
        {
            continue;
        }

        char* token = strtok(campos[7], ",");
        while (token != NULL)
        {
            if (!convertir_entero(token, &id_vecina))
            {
                printf("Error en la línea %d: la vecina '%s' no es un ID válido.\n", numero_linea, token);
            }
            else if (buscar_vertice(grafo, id_vecina) == NULL)
            {
                printf("Error en la línea %d: la vecina %d no existe.\n", numero_linea, id_vecina);
            }
            else if (es_secreta)
            {
                insertar_id(&secreta->vecinas, id_vecina);
            }
            else
            {
                agregar_arista(grafo, id, id_vecina);
            }
            token = strtok(NULL, ",");
        }
    }
}

//=============== FUNCIÓN PRINCIPAL ===============

/**
 * @brief Carga la estructura completa de una mazmorra desde un archivo de texto en dos pasadas
 * 
 * @param ruta Cadena con la ruta del archivo de configuracion de la mazmorra
 * @param grafo Puntero al grafo antes inicializado donde se cargan vertices y aristas
 * @param arbol Puntero al ABB antes iniciado donde se guardan las habitaciones visibles
 * @param secretas Puntero a lista secretas donde se guardan las habitaciones ocultas
 * @param id_inicio Puntero de salida donde se escribe el ID de la habitacion de inicio
 * 
 * @return int 1 si el mapa se cargo con exito
 */
int cargar_mazmorra(char* ruta, Grafo* grafo, ABB* arbol, ListaSecretas* secretas, int* id_inicio)
{
    int cantidad_inicio;
    FILE* archivo = fopen(ruta, "r");
    if (archivo == NULL)
    {
        printf("Error Fatal: no se pudo abrir el archivo.\n");
        return 0;
    }

    Lista aceptadas;
    crear_lista(&aceptadas);
    *id_inicio = -1;

    cantidad_inicio = primera_pasada(archivo, grafo, arbol, secretas, &aceptadas, id_inicio);

    if (cantidad_inicio != 1)
    {
        printf("Error Fatal: debe existir una habitación INICIO\n", cantidad_inicio);
        destruir_lista(&aceptadas);
        fclose(archivo);
        return 0;
    }

    rewind(archivo);
    segunda_pasada(archivo, grafo, secretas, &aceptadas);

    destruir_lista(&aceptadas);
    fclose(archivo);
    return 1;
}