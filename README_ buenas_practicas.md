# Buenas prácticas

## Modularización

El código se divide en módulos. <br>

Los módulos se encuentran en el README principal. <br>

Cada módulo busca encargarse de una responsabilidad específica para evitar concentrar toda la lógica del programa en un solo archivo.

## Organización de las funciones

Las funciones deben realizar una tarea específica y evitar mezclar responsabilidades diferentes. <br>


## Manejo de memoria

Cuando se utilice memoria dinámica, el programa debe comprobar que la asignación haya sido exitosa. Toda memoria reservada debe ser liberada cuando deje de utilizarse. Se evitan fugas de memoria y accesos a memoria que ya haya sido liberada. <br>

## Comentarios y documentación

Los comentarios se utilizarán principalmente para explicar partes del código cuya lógica pueda resultar compleja. <br>
Las funciones importantes deberán estar documentadas <br>

Se evitarán comentarios innecesarios que simplemente repitan lo que hace el código.

## Compilación

El proyecto cuenta con un Makefile que permite compilar y ejecutar el programa.
