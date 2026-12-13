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

 ## Requisitos 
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
| node_adyacente.h |  Define los nodos que representan las conexiones entre vértices. |
| grafo_lista.h | Declara la clase grafoLista<T>.  |
| grafo_lista.cpp | Contiene las operaciones de la implementación mediante listas de adyacencia. |
|grafo_matriz.h |  Declara la clase grafoMatriz<T>. |
| grafo_matriz.cpp | Contiene las operaciones de la implementación mediante matrices de adyacencia. |
| recorridos.h |  Declara los algoritmos BFS, DFS y camino más corto.  |
| recorridos.cpp | Implementa los algoritmos de recorrido y búsqueda para ambas representaciones. |

## Implementación de la biblioteca

### 1. Lista de adyacencia

La representación mediante listas de adyacencia utiliza los nodos enlazados para almacenar los vértices y sus conexiones.

Está compuesta por las clases `NodeVertice<T>`, `NodeAdyacente<T>` y `grafoLista<T>`.

#### Clase `NodeVertice<T>`

Representa cada vértice del grafo. Almacena el dato que lo identifica, un puntero al siguiente vértice y un puntero a su lista de adyacencias.

**Atributos:**

| Atributo | Tipo | Descripción |
|---|---|---|
| `data` | `T` | Dato que identifica al vértice. |
| `next` | `NodeVertice<T>*` | Puntero al siguiente vértice. |
| `adyacentes` | `NodeAdyacente<T>*` | Puntero al primer nodo de adyacencia. |

**Constructor:**

`NodeVertice(T data)`

Inicializa el vértice con el dato recibido y establece sus punteros en `NULL`.

**Funciones:**

| Función | Descripción | Retorno |
|---|---|---|
| `getData()` | Obtiene el dato del vértice. | `T` |
| `getNext()` | Obtiene el siguiente vértice. | `NodeVertice<T>*` |
| `getAdyacentes()` | Obtiene el primer nodo de adyacencia. | `NodeAdyacente<T>*` |
| `setNext()` | Establece el siguiente vértice. | `void` |
| `setAdyacentes()` | Establece el primer nodo de adyacencia. | `void` |

**Destructor:**

`~NodeVertice()`

Recorre y libera los nodos de adyacencia asociados al vértice mediante `delete`.

#### Clase `NodeAdyacente<T>`

Representa una conexión entre dos vértices. Almacena un puntero al vértice de destino, el peso de la conexión y un puntero al siguiente nodo de adyacencia.

**Atributos:**

| Atributo | Tipo | Descripción |
|---|---|---|
| `vertice` | `NodeVertice<T>*` | Puntero al vértice de destino. |
| `weight` | `double` | Peso de la conexión. |
| `next` | `NodeAdyacente<T>*` | Puntero al siguiente nodo de adyacencia. |

**Constructor:**

`NodeAdyacente(NodeVertice<T>* vertice, double weight)`

Inicializa la conexión con el vértice de destino y el peso recibido. El puntero al siguiente nodo comienza en `NULL`.

**Funciones:**

| Función | Descripción | Retorno |
|---|---|---|
| `getVertice()` | Obtiene el vértice de destino. | `NodeVertice<T>*` |
| `getWeight()` | Obtiene el peso de la conexión. | `double` |
| `getNext()` | Obtiene el siguiente nodo de adyacencia. | `NodeAdyacente<T>*` |
| `setNext()` | Establece el siguiente nodo de adyacencia. | `void` |

#### Clase `grafoLista<T>`

Implementa un grafo mediante listas de adyacencia. Cada vértice se almacena mediante un nodo `NodeVertice<T>` y sus conexiones mediante nodos `NodeAdyacente<T>`.

**Atributos:**

| Atributo | Tipo | Descripción |
|---|---|---|
| `head` | `NodeVertice<T>*` | Puntero al primer vértice del grafo. |
| `numeroVertices` | `int` | Cantidad de vértices almacenados. |
| `dirigido` | `bool` | Indica si el grafo es dirigido o no dirigido. |

**Constructor:**

`grafoLista(bool dirigido)`

Inicializa el grafo sin vértices, establece `head` en `NULL` y `numeroVertices` en cero.

El parámetro `dirigido` determina el tipo de grafo:

- `true`: grafo dirigido.
- `false`: grafo no dirigido.

**Funciones públicas:**

| Función | Parámetros | Retorno | Descripción |
|---|---|---|---|
| `getHead()` | Ninguno | `NodeVertice<T>*` | Obtiene el primer vértice del grafo. |
| `insertarVertice(T data)` | Dato del vértice | `bool` | Inserta un vértice si no existe previamente. |
| `insertarArista(T VerticeOrigen, T VerticeDestino, double weight)` | Origen, destino y peso | `bool` | Establece una conexión entre dos vértices. |
| `eliminarVertice(T data)` | Dato del vértice | `bool` | Elimina un vértice y sus conexiones. |
| `eliminarArista(T VerticeOrigen, T VerticeDestino)` | Origen y destino | `bool` | Elimina la conexión entre dos vértices. |
| `mostrarGrafo()` | Ninguno | `void` | Muestra los vértices y sus conexiones. |

**Funcionamiento de las operaciones:**

- `insertarVertice()`: comprueba si el vértice ya existe. Si no está registrado, crea un nuevo nodo y lo incorpora al inicio de la lista. Devuelve `true` si se inserta y `false` si ya existe o se alcanza el límite de vértices representable por `int`.
- `insertarArista()`: busca los vértices de origen y destino. Si ambos existen y no se encuentra una conexión duplicada, crea el nodo de adyacencia y almacena su peso. En grafos no dirigidos también crea la conexión inversa.
- `eliminarVertice()`: localiza el vértice, lo retira de la lista y elimina las conexiones que apuntan a él. También libera la memoria utilizada por sus nodos.
- `eliminarArista()`: busca y elimina la conexión entre los vértices indicados. En grafos no dirigidos también elimina la conexión inversa.
- `mostrarGrafo()`: recorre los vértices y muestra sus conexiones junto con los pesos correspondientes.

Las funciones de inserción y eliminación devuelven `true` cuando la operación se realiza correctamente y `false` cuando no puede realizarse.

**Destructor:**

`~grafoLista()`

Recorre la lista de vértices y libera la memoria de cada nodo. El destructor de cada vértice también libera sus nodos de adyacencia.

La clase tiene deshabilitados el constructor de copia y el operador de asignación para evitar copias superficiales de los punteros.

### 2. Matriz de adyacencia

La representación mediante matrices utiliza un arreglo dinámico para almacenar los vértices y una matriz bidimensional para representar las conexiones entre ellos.

#### Clase `grafoMatriz<T>`

Implementa un grafo mediante una matriz de adyacencia.

**Atributos:**

| Atributo | Tipo | Descripción |
|---|---|---|
| `vertices` | `T*` | Arreglo dinámico que almacena los vértices. |
| `matriz` | `int**` | Matriz bidimensional que almacena los pesos de las conexiones. |
| `numeroVertices` | `int` | Cantidad actual de vértices. |
| `capacidad` | `int` | Capacidad disponible del arreglo y la matriz. |
| `dirigido` | `bool` | Indica si el grafo es dirigido o no dirigido. |

**Constructor:**

`grafoMatriz(bool dirigido, int capacidadInicial = 10)`

Inicializa el grafo con la dirección indicada y una capacidad inicial determinada.

- `dirigido`: establece si el grafo es dirigido o no dirigido.
- `capacidadInicial`: cantidad inicial de posiciones disponibles. Si el valor no es positivo, se utiliza una capacidad de 10.

Inicializa el arreglo de vértices y la matriz de adyacencia con valores en cero.

**Funciones privadas:**

| Función | Parámetros | Retorno | Descripción |
|---|---|---|---|
| `validarIndice(int idx)` | Índice | `void` | Comprueba que un índice esté dentro del rango de vértices existentes. |
| `buscarIndice(const T& data)` | Dato del vértice | `int` | Busca la posición de un vértice. Devuelve `-1` si no existe. |
| `sumaSegura(int a, int b)` | Dos enteros | `int` | Realiza una suma controlando posibles desbordamientos. |
| `redimensionar(int nuevaCapacidad)` | Nueva capacidad | `void` | Aumenta la capacidad del arreglo y de la matriz. |

**Funcionamiento de las funciones privadas:**

- `validarIndice()`: comprueba que el índice sea mayor o igual a cero y menor que la cantidad actual de vértices. Si no cumple estas condiciones, lanza una excepción `out_of_range`.
- `buscarIndice()`: recorre el arreglo de vértices para localizar el dato solicitado.
- `sumaSegura()`: comprueba los límites de los valores enteros antes de realizar la suma. Si existe riesgo de desbordamiento, devuelve `INT_MAX` o `INT_MIN`, según corresponda.
- `redimensionar()`: reserva nuevos arreglos, copia los vértices y las conexiones existentes, libera la memoria anterior y actualiza la capacidad.

**Funciones públicas:**

| Función | Parámetros | Retorno | Descripción |
|---|---|---|---|
| `insertarVertice(T data)` | Dato del vértice | `void` | Agrega un vértice al grafo. |
| `insertarArista(T origen, T destino, int weight = 1)` | Origen, destino y peso | `void` | Establece una conexión entre dos vértices. |
| `eliminarVertice(T data)` | Dato del vértice | `void` | Elimina un vértice y actualiza la matriz. |
| `eliminarArista(T origen, T destino)` | Origen y destino | `void` | Elimina una conexión entre dos vértices. |
| `mostrarGrafo()` | Ninguno | `void` | Muestra los vértices y la matriz de adyacencia. |
| `getNumeroVertices()` | Ninguno | `int` | Obtiene la cantidad actual de vértices. |
| `getVertice(int idx)` | Índice | `T` | Obtiene el dato de un vértice según su posición. |
| `getPeso(int u, int v)` | Índices de origen y destino | `int` | Obtiene el peso de una conexión. |

**Funcionamiento de las operaciones:**

- `insertarVertice()`: comprueba si el vértice ya existe. Si la capacidad está completa, duplica la capacidad mediante `redimensionar()`. Después almacena el nuevo vértice y prepara su fila y columna en la matriz.
- `insertarArista()`: busca las posiciones de los vértices de origen y destino y almacena el peso en la matriz. Si el grafo es no dirigido, también registra la conexión inversa. Si alguno de los vértices no existe, lanza una excepción `invalid_argument`.
- `eliminarVertice()`: localiza el vértice, reorganiza el arreglo y las filas y columnas de la matriz para retirar su posición y actualizar la cantidad de vértices.
- `eliminarArista()`: establece en cero la posición correspondiente a la conexión. En grafos no dirigidos también elimina la conexión inversa.
- `mostrarGrafo()`: muestra los vértices registrados y la matriz de adyacencia.
- `getNumeroVertices()`: devuelve la cantidad actual de vértices.
- `getVertice()`: obtiene el dato almacenado en una posición determinada. Comprueba el índice antes de acceder al arreglo.
- `getPeso()`: obtiene el peso de una conexión utilizando las posiciones de los vértices. Valida ambos índices antes de consultar la matriz.

**Destructor:**
`~grafoMatriz()`
Libera la memoria dinámica reservada para las filas de la matriz, el arreglo de punteros y el arreglo de vértices.

**Consideración sobre los pesos:**

El valor `0` representa la ausencia de una conexión en la matriz. Por tanto, no se distingue una arista con peso cero de una posición sin conexión.

## Tipos de datos

Las clases `grafoLista<T>` y `grafoMatriz<T>` utilizan plantillas para permitir diferentes tipos de datos en los vértices.

En el programa principal se prueban los siguientes tipos:

| Tipo | Descripción |
|---|---|
| `int` | Vértices representados mediante números enteros. |
| `string` | Vértices representados mediante cadenas de texto. |
| `char` | Vértices representados mediante caracteres. |
| `double` | Vértices representados mediante números decimales. |
| `Ciudad` | Estructura personalizada que contiene un identificador y el nombre de una ciudad. |

Para utilizar una estructura personalizada, esta debe proporcionar las operaciones de comparación necesarias para identificar los vértices. También debe contar con una sobrecarga del operador `<<` si se desea mostrar su contenido mediante `cout`.

## Usar libreria en otro programa 
para ejecutar el programa se deben incluir los archivos correspondientes 

**Archivos necesarios**

- **Listas de adyacencia:** `node_lista.h`, `node_adyacente.h`, `grafo_lista.h` y `grafo_lista.cpp`.
- **Matrices de adyacencia:** `grafo_matriz.h` y `grafo_matriz.cpp`.
- **Algoritmos:** `recorridos.h` y `recorridos.cpp`.
```cpp
#include "grafo_lista.h"
#include "grafo_lista.cpp"

#include "grafo_matriz.h"
#include "grafo_matriz.cpp"

#include "recorridos.h"
#include "recorridos.cpp"
```

También se deben configurar las rutas de inclusión correspondientes a las carpetas Lista, Matriz y Recorridos.

## Manejo de memoria y validaciones

La biblioteca utiliza memoria dinámica para almacenar las estructuras de los grafos.

En la implementación mediante listas, los vértices y las conexiones se almacenan mediante nodos enlazados y punteros. Los destructores se encargan de liberar los nodos y sus respectivas adyacencias.

En la implementación mediante matrices, se utilizan arreglos dinámicos para almacenar los vértices y las filas de la matriz. El destructor libera la memoria reservada.

También se incorporan validaciones para controlar diferentes situaciones:

- Comprobación de vértices existentes antes de insertar conexiones.
- Validación de índices al acceder a posiciones de la matriz.
- Comprobaciones de desbordamiento en operaciones de capacidad y suma.
- Control de vértices y conexiones duplicadas en la implementación mediante listas.
- Comprobación de pesos negativos durante la búsqueda de caminos más cortos.
- Manejo de excepciones para comunicar determinadas operaciones inválidas.


> Proyecto de **Estructuras Dinámicas de Datos** ·Integrantes  _Santiago Rosania_  y _Steven Rosales_ · 

