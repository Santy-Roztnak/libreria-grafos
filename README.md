# libreria-grafos

Biblioteca de grafos desarrollada en C++ , permite crear , modificar y recorrer grafos mediante listas y matrices de adyacencia 

## Caracteristicas

- **Dos representaciones:** listas de adyacencia (`grafoLista`) y matrices de adyacencia (`grafoMatriz`).
- **Genérica:** las clases utilizan plantillas (`template <class T>`) para permitir diferentes tipos de datos en los vértices.
- **Grafos dirigidos y no dirigidos:** configuración mediante un parámetro booleano en el constructor.
- **Grafos ponderados:** permite asignar pesos a las aristas.
- **Operaciones básicas:** inserción y eliminación de vértices y aristas.
- **Recorridos:** implementación de BFS y DFS para ambas representaciones.
- **Caminos más cortos:** búsqueda de rutas de menor peso mediante el algoritmo de Dijkstra.
- **Gestión de memoria dinámica:** utilización de punteros y liberación de memoria en las estructuras.
- **Validaciones:** comprobaciones de vértices existentes, índices y desbordamiento en las operaciones correspondientes.
- **Redimensionamiento dinámico:** la matriz de adyacencia aumenta su capacidad cuando se alcanza el límite establecido.

 ## Requesitos 
- Un compilador con soporte de **C++17** (GCC / MinGW-w64).
- Archivo **Makefile** para automatizar la compilación, ejecución y limpieza del proyecto.
- Terminal o consola para ejecutar los comandos.

## Comandos para ejecutar 
- **Compilación directa**  compilar desde la carpeta principal del proyecto

```bash  g++ -std=c++17 -Wall -Wextra -Isrc/Lista -Isrc/Matriz -Isrc/Recorridos src/main.cpp -o bin/prueba_basica.exe  ```

- **Makefile**
```bash
mingw32-make    #compilar el codigo  
mingw32-make run  #Ejecutar el programa
mingw32-make clean   #Eliminar el ejecutable generado
```
El ejecutable principal es bin/prueba_basica.exe. Al ejecutarlo, se realizan diferentes pruebas de funcionamiento de las dos representaciones, incluyendo inserción y eliminación de elementos, recorridos, caminos más cortos y grafos dirigidos y no dirigidos.
- ## Estructura del proyecto
 ```text
Libreria-Grafos/
├── Makefile
├── README.md
├── bin/      #ejecutable del programa 
│   └── prueba_basica.exe
└── src/    # librería de archivos 
    ├── main.cpp   #programa principal con casos de prueba 
    ├── Lista/
    │   ├── node_lista.h
    │   ├── node_adyacente.h
    │   ├── grafo_lista.h
    │   └── grafo_lista.cpp
    ├── Matriz/
    │   ├── grafo_matriz.h
    │   └── grafo_matriz.cpp
    └── Recorridos/
        ├── recorridos.h
        └── recorridos.cpp
```
la librería se encuentra completa con sus implementaciones en la carpeta src 

| Archivo | Descripcion |
|---|--|
| main.cpp |  Contiene el programa principal y los casos de prueba. |
| node_lista.h | Define los nodos que almacenan los vértices y sus adyacencias |
| node_adyacente.coo |  Define los nodos que representan las conexiones entre vértices. |
| grafo_lista.h | Declara la clase grafoLista<T>.  |
| grafo_lista.cpp | Contiene las operaciones de la implementación mediante listas de adyacencia. |
|grafo_matriz.h |  Declara la clase grafoMatriz<T>. |
| grafo_matriz.cpp | Contiene las operaciones de la implementación mediante listas de adyacencia. |
| recorridos.h |  Declara los algoritmos BFS, DFS y camino más corto.  |
| recorridos.cpp | Implementa los algoritmos de recorrido y búsqueda para ambas representaciones. |


## Usar libreria en otro programa 
para ejecutar el programa se deben incluir los archivos correspondientes 

```cpp
#include "grafo_lista.h"
#include "grafo_lista.cpp"

#include "grafo_matriz.h"
#include "grafo_matriz.cpp"

#include "recorridos.h"
#include "recorridos.cpp"
```

También se deben configurar las rutas de inclusión correspondientes a las carpetas Lista, Matriz y Recorridos.



> Proyecto de **Estructuras Dinámicas de Datos** ·Integrantes  _Santiago Rosania_  y _Steven Rosales_ · 

