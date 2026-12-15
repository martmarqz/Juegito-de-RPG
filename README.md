# Juego RPG

## Descripción

El personaje comienza en la habitación de tipo inicio y explora una mazmorra formada por habitaciones conectadas por pasillos. El mapa se carga desde un archivo de texto al iniciar el programa. <br>

Desde el menú el jugador puede consultar una habitación, ver sus vecinas, moverse, buscar la ruta más corta hacia otra habitación, explorar las habitaciones alcanzables, listar todas las habitaciones, ver las habitaciones a k pasillos, buscar pasadizos secretos, quemar una habitación vecina y revisar las habitaciones visitadas. <br>

El proyecto utiliza un grafo, un árbol binario de búsqueda, listas enlazadas y una cola implementados desde cero.

## Organización de los archivos

Los headers (.h) están en inc/ y el código fuente (.c) en src/. <br>

- abb: árbol binario de búsqueda que guarda las habitaciones ordenadas por ID <br>
- cargador: lectura del archivo de la mazmorra en dos pasadas, validación de errores por línea y lista de habitaciones secretas pendientes. <br>
- cola: implementación de la cola usada por BFS. <br>
- grafo: mapa de la mazmorra con listas de adyacencia (agregar y eliminar vértices y aristas, obtener vecinas). <br>
- habitacion: definición de la habitación, sus tipos y su creación. <br>
- lista: implementación de la lista enlazada de IDs. <br>
- main: punto de entrada; recibe el archivo del mapa e inicia el juego. <br>
- mazmorra: une el grafo, el ABB, las secretas y el personaje; descubre pasadizos y quema habitaciones. <br>
- menu: menú principal, lectura y validación de entradas del usuario. <br>
- personaje: habitación actual, habitaciones visitadas, movimiento y encuentro con enemigos. <br>
- recorrido: algoritmos BFS (ruta más corta y habitaciones a k pasillos) y DFS (habitaciones alcanzables). <br>

## Organización del proyecto

El proyecto fue desarrollado de forma individual. <br>

## Convención de nombres

Se utilizará snake_case como convención de nombres para variables y funciones.

## Formato del mapa

Cada línea del archivo representa una habitación con ocho campos separados por un |: <br>

id|nombre|descripcion|tipo|tesoro|enemigo|oculta|vecinas <br>

Las líneas vacías y las que empiezan con `#` se ignoran. Un guion (`-`) indica un campo vacío. El archivo de ejemplo es mazmorra.txt.

## Compilación

El proyecto incluye un Makefile para compilar y ejecutar el programa. <br>

La compilación se realiza mediante: <br>

make <br>

La ejecución del programa se realiza mediante: <br>

make run <br>

Para usar otro archivo de mapa: <br>

make run MAPA=otro.txt <br>

Otros comandos: <br>

- make valgrind: ejecuta el programa con valgrind para revisar fugas de memoria. <br>
- make clean: borra los objetos y el ejecutable. <br>
- make rebuild: limpia y vuelve a compilar. <br>