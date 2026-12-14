#include<stdio.h>
#include "mazmorra.h"
#include "menu.h"

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        printf("Uso: %s <archivo_mapa>\n", argv[0]);
        return 1;
    }

    Mazmorra mazmorra;
    if (!iniciar_mazmorra(&mazmorra, argv[1]))
    {
        return 1;
    }

    ejecutar_menu(&mazmorra);
    destruir_mazmorra(&mazmorra);
    return 0;
}