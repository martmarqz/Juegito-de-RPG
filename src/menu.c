#include "menu.h"

//=============== AUXILIARES ===============

/**
 * @brief Descarta lo que quedo si la linea leida no entra completa
 *
 * @param buffer Texto que se lee
 */
void descartar_resto_linea(char* buffer)
{
    int c;
    if (strchr(buffer, '\n') != NULL)
    {
        return;
    }
    c = getchar();
    while (c != '\n' && c != EOF)
    {
        c = getchar();
    }
}

/**
 * @brief Lee una linea y la convierte a entero
 *
 * @param valor Puntero donde se guarda el num leido
 *
 * @return int 1 si se leyo un num valido
 */
int leer_entero(int* valor)
{
    char entrada[64];
    if (fgets(entrada, sizeof(entrada), stdin) == NULL)
    {
        return -1;
    }
    if (strchr(entrada, '\n') == NULL && !feof(stdin))
    {
        descartar_resto_linea(entrada);
        return 0;
    }

    char* fin;
    long numero = strtol(entrada, &fin, 10);
    if (fin == entrada)
    {
        return 0;
    }
    if (numero < -2147483647 - 1 || numero > 2147483647)
    {
        return 0;
    }
    while (*fin == ' ' || *fin == '\n' || *fin == '\r')
    {
        fin++;
    }
    if (*fin != '\0')
    {
        return 0;
    }

    *valor = (int) numero;
    return 1;
}

/**
 * @brief Muestra un mensaje y pide el ingreso de un num entero
 * 
 * @param mensaje Texto que se mostrara como solicitud
 * @param valor Puntero de salida donde se guarda el entero ingresado si la lectura es valida
 * 
 * @return int 1 si se leyo un num entero valido
 */
int pedir_entero(char* mensaje, int* valor)
{
    printf("%s", mensaje);
    if (leer_entero(valor) != 1)
    {
        printf("Entrada no válida. Debes ingresar un número.\n");
        return 0;
    }
    return 1;
}

/**
 * @brief Convierte un valor enum en texto
 * 
 * @param tipo Valor enum que se va a convertir a texto
 * 
 * @return char* Puntero a una cadena con el nombre del tipo de habitación.
 */
char* tipo_a_texto(TipoHabitacion tipo)
{
    switch (tipo)
    {
        case START:
            return "INICIO";
        case TREASURE:
            return "TESORO";
        case END:
            return "JEFE";
        case COMBAT:
            return "COMBATE";
        case EMPTY:
            return "VACIA";
        case SECRET:
            return "SECRETA";
        default:
            return "DESCONOCIDO";
    }
}

/**
 * @brief Imprime por consola los ID de una lista separadas por comas.
 * 
 * @param lista Puntero a la estructura lista de los ID se desean mostrar.
 */
void imprimir_ids(Lista* lista)
{
    NodoLista* actual = lista->head;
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
 * @brief Obtiene la habitacion en la que se encuentra el personaje
 * 
 * @param mazmorra Puntero a la estructura mazmorra que contiene el estado del juego
 * 
 * @return Habitacion* Puntero a la estructura habitacion actual
 */
Habitacion* habitacion_actual(Mazmorra* mazmorra)
{
    return buscar_abb(&mazmorra->arbol, mazmorra->personaje.id_actual);
}

//=============== OPCIONES ===============

/**
 * @brief Muestra el menu principal de opciones junto con la ubicacion actual del jugador
 *
 * @param mazmorra Puntero a la estructura mazmorra con el estado actual de la partida
 */
void mostrar_menu(Mazmorra* mazmorra)
{
    Habitacion* actual = habitacion_actual(mazmorra);
    printf("\n===== MENÚ PRINCIPAL =====\n");
    printf("Habitación actual: %s (ID %d)\n", actual->name, actual->id);
    printf("1. Consultar habitación\n");
    printf("2. Mostrar habitaciones vecinas\n");
    printf("3. Moverse a una habitación vecina\n");
    printf("4. Buscar ruta hacia otra habitación\n");
    printf("5. Explorar habitaciones alcanzables\n");
    printf("6. Mostrar todas las habitaciones\n");
    printf("7. Mostrar habitaciones a k pasillos\n");
    printf("8. Buscar pasadizos secretos\n");
    printf("9. Quemar una habitación\n");
    printf("10. Mostrar habitaciones visitadas\n");
    printf("11. Salir\n");
    printf("> ");
}

/**
 * @brief Solicita un ID de habitacion y muestra detalles completos
 * 
 * @param mazmorra Puntero a la estructura mazmorra que contiene el arbol de habitaciones
 */
void opcion_consultar(Mazmorra* mazmorra)
{
    int id;
    if (!pedir_entero("Ingresa el ID de la habitación: ", &id)) 
    {
        return;
    }

    Habitacion* h = buscar_abb(&mazmorra->arbol, id);
    if (h == NULL)
    {
        printf("No existe una habitación con ID %d.\n", id);
        return;
    }

    printf("------ %s (ID %d) ------\n", h->name, h->id);
    printf("Descripción: %s\n", h->description);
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
 * @brief Muestra las habitaciones vecinas a la ubicacion actual del personaje.
 * 
 * @param mazmorra Puntero a la estructura mazmorra
 */
void opcion_vecinas(Mazmorra* mazmorra)
{
    Habitacion* actual = habitacion_actual(mazmorra);
    printf("Habitación actual: %s (ID %d)\n", actual->name, actual->id);

    Lista* vecinas = obtener_vecinas(&mazmorra->grafo, actual->id);
    if (vecinas == NULL || vecinas->head == NULL)
    {
        printf("No hay habitaciones vecinas.\n");
        return;
    }

    printf("Habitaciones vecinas:\n");
    NodoLista* vecina = vecinas->head;
    while (vecina != NULL)
    {
        Habitacion* h = buscar_abb(&mazmorra->arbol, vecina->id);
        if (h != NULL)
        {
            printf(" - %s (ID %d)\n", h->name, h->id);
        }
        vecina = vecina->nextNode;
    }
}

/**
 * @brief Solicita el ID de una habitacion vecina y mueve al personaje hacia ella
 * 
 * @param mazmorra Puntero a la estructura mazmorra
 */
void opcion_moverse(Mazmorra* mazmorra)
{
    int id;
    if (!pedir_entero("Ingresa el ID de la habitación vecina: ", &id)) 
    {
        return;
    }
    mover_a_vecina(&mazmorra->personaje, &mazmorra->grafo, &mazmorra->arbol, id);
}

/**
 * @brief Busca la ruta mas corta hacia una habitacion destino y permite recorrerla
 * 
 * @param mazmorra Puntero a la estructura mazmorra
 */
void opcion_ruta(Mazmorra* mazmorra)
{
    int destino, pasillos;
    char respuesta[16];
    if (!pedir_entero("Ingresa el ID de la habitación de destino: ", &destino)) 
    {
        return;
    }

    Habitacion* actual = habitacion_actual(mazmorra);
    Habitacion* h_destino = buscar_abb(&mazmorra->arbol, destino);
    if (h_destino == NULL)
    {
        printf("No existe una habitación con ID %d.\n", destino);
        return;
    }

    Lista ruta;
    crear_lista(&ruta);
    pasillos = bfs_ruta(&mazmorra->grafo, actual->id, destino, &ruta);

    if (pasillos == -1)
    {
        printf("No existe una ruta desde %s (ID %d) hasta %s (ID %d).\n", actual->name, actual->id, h_destino->name, h_destino->id);
        destruir_lista(&ruta);
        return;
    }

    printf("Ruta encontrada: ");
    NodoLista* paso = ruta.head;
    while (paso != NULL)
    {
        Habitacion* h = buscar_abb(&mazmorra->arbol, paso->id);
        printf("%d (%s)", paso->id, h->name);
        if (paso->nextNode != NULL)
        {
            printf(" -> ");
        }
        paso = paso->nextNode;
    }
    printf("\nCantidad de pasillos: %d\n", pasillos);

    if (pasillos > 0)
    {
        printf("Deseas recorrer esta ruta? (S/N): ");
        
        if (fgets(respuesta, sizeof(respuesta), stdin) != NULL
            && (respuesta[0] == 'S' || respuesta[0] == 's'))
        {
            paso = ruta.head->nextNode;
            while (paso != NULL && paso->nextNode != NULL)
            {
                insertar_id(&mazmorra->personaje.visitadas, paso->id);
                paso = paso->nextNode;
            }
            entrar_habitacion(&mazmorra->personaje, &mazmorra->arbol, destino);
        }
    }
    destruir_lista(&ruta);
}

/**
 * @brief Muestra todas las habitaciones posibles desde la posicion actual
 * 
 * @param mazmorra Puntero a la estructura mazmorra
 */
void opcion_alcanzables(Mazmorra* mazmorra)
{
    Habitacion* actual = habitacion_actual(mazmorra);
    Lista alcanzables;
    crear_lista(&alcanzables);

    dfs_alcanzables(&mazmorra->grafo, actual->id, &alcanzables);
    printf("Habitaciones alcanzables desde %s (ID %d):\n", actual->name, actual->id);
    imprimir_ids(&alcanzables);

    destruir_lista(&alcanzables);
}

/**
 * @brief Muestra todas las habitaciones activas de la mazmorra ordenadas por ID.
 * 
 * @param mazmorra Puntero a la estructura mazmorra
 */
void opcion_todas(Mazmorra* mazmorra)
{
    printf("Habitaciones de la mazmorra:\n");
    inorden_abb(mazmorra->arbol.root);
}

static void opcion_k_pasillos(Mazmorra* mazmorra)
{
    int k, cantidad;
    if (!pedir_entero("Ingresa k: ", &k)) 
    {
        return;
    }
    if (k < 0)
    {
        printf("k debe ser mayor o igual a 0.\n");
        return;
    }

    Habitacion* actual = habitacion_actual(mazmorra);
    Lista resultado;
    crear_lista(&resultado);

    cantidad = bfs_a_k_pasillos(&mazmorra->grafo, actual->id, k, &resultado);
    printf("Habitaciones a %d pasillos de %s (ID %d): ", k, actual->name, actual->id);
    if (cantidad <= 0)
    {
        printf("ninguna\n");
    }
    else
    {
        imprimir_ids(&resultado);
    }
    destruir_lista(&resultado);
}

/**
 * @brief Pide el ID de una habitacion vecina y la destruye por siempre
 * 
 * @param mazmorra Puntero a la estructura mazmorra donde se ejecutara la accion
 */
void opcion_quemar(Mazmorra* mazmorra)
{
    int id;
    if (!pedir_entero("Ingresa el ID de la habitación vecina a quemar: ", &id)) 
    {
        return;
    }
    quemar_habitacion(mazmorra, id);
}

//=============== MENÚ PRINCIPAL ===============

/**
 * @brief Ejecuta el bucle principal del menu
 * 
 * @param mazmorra Puntero a la estructura mazmorra anteriormente inicializada con el estado de la partida
 */
void ejecutar_menu(Mazmorra* mazmorra)
{
    int opcion = 0;
    while (opcion != 11)
    {
        mostrar_menu(mazmorra);
        int leido = leer_entero(&opcion);
        if (leido == -1)
        {
            printf("\nFin de la entrada. Saliendo del juego.\n");
            break;
        }
        if (leido == 0)
        {
            printf("Opcion nula\n");
            opcion = 0;
            continue;
        }

        switch (opcion)
        {
            case 1:  
                opcion_consultar(mazmorra);   
                break;
            case 2:  
                opcion_vecinas(mazmorra);     
                break;
            case 3:  
                opcion_moverse(mazmorra);     
                break;
            case 4:  
                opcion_ruta(mazmorra);        
                break;
            case 5:  
                opcion_alcanzables(mazmorra); 
                break;
            case 6:  
                opcion_todas(mazmorra);       
                break;
            case 7:  
                opcion_k_pasillos(mazmorra);  
                break;
            case 8:  
                buscar_pasadizos(mazmorra);   
                break;
            case 9:  
                opcion_quemar(mazmorra);      
                break;
            case 10: 
                mostrar_visitadas(&mazmorra->personaje); 
                break;
            case 11: 
                printf("Hasta pronto, explorador!, Bien jugado\n"); 
                break;
            default: 
                printf("Opcion nula\n"); 
                break;
        }
    }
}