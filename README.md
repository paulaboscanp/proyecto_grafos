#libreria de grafos

el proyecto consiste en una libreria que permite trabajar con grafos utilizando listas y matrices de adyacencia. se utilizaron templates para poder trabajar con diferentes tipos de datos.

## funciones

- crear grafos dirigidos y no dirigidos
- agregar y eliminar vertices
- agregar y eliminar aristas
- buscar vertices y aristas
- mostrar el grafo
- consultar el grado y orden
- realizar recorridos bfs y dfs
- buscar el camino mas corto
- cargar datos de ejemplo

## archivos

- `nodo.h`: estructura de los nodos y aristas
- `grafo_lista.h`: implementacion con listas
- `grafo_matriz.h`: implementacion con matrices
- `algoritmos.h`: recorridos y camino mas corto
- `grafos.h`: incluye toda la libreria
- `main.cpp`: menu principal del programa
- `pruebas.cpp`: pruebas de funcionamiento
- `datos.txt`: datos de ejemplo
- `Makefile`: compilacion y ejecucion del programa

## consideraciones

- no se utilizaron vectores
- los pesos no pueden ser negativos
- si no se indica un peso se utiliza 1
- la capacidad maxima de la matriz es de 5000 vertices
- los tipos de datos deben permitir la construccion por copia
- en grafos dirigidos se calcula el grado de salida
- el ejecutable fue compilado en macos

se realizaron pruebas con diferentes tipos de datos, indices invalidos, desbordamientos y manejo de memoria.
