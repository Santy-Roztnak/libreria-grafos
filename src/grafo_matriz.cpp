#ifndef GRAFO_MATRIZ_CPP
#define GRAFO_MATRIZ_CPP
#include "grafo_matriz.h"
#include <climits>
#include <stdexcept>
using namespace std;

template <class T>
void grafoMatriz<T>::validarIndice(int idx) const {
    if (idx < 0 || idx >= numeroVertices) {
        throw out_of_range("Indice de vertice fuera de rango.");
    }
}

template <class T>
int grafoMatriz<T>::buscarIndice(const T& data) const {
    for (int i = 0; i < numeroVertices; i++) {
        if (vertices[i] == data) {
            return i;
        }
    }
    return -1;
}

template <class T>
int grafoMatriz<T>::sumaSegura(int a, int b) const {
    if (b > 0 && a > INT_MAX - b) {
        return INT_MAX;
    }
    if (b < 0 && a < INT_MIN - b) {
        return INT_MIN;
    }
    return a + b;
}

template <class T>
void grafoMatriz<T>::redimensionar(int nuevaCapacidad) {
    if (nuevaCapacidad <= 0 || nuevaCapacidad < numeroVertices) {
        throw invalid_argument("Capacidad invalida para redimensionar.");
    }

    T* nuevosVertices = new T[nuevaCapacidad];
    int** nuevaMatriz = new int*[nuevaCapacidad];

    for (int i = 0; i < nuevaCapacidad; i++) {
        nuevaMatriz[i] = new int[nuevaCapacidad];
        for (int j = 0; j < nuevaCapacidad; j++) {
            nuevaMatriz[i][j] = 0;
        }
    }

    for (int i = 0; i < numeroVertices; i++) {
        nuevosVertices[i] = vertices[i];
        for (int j = 0; j < numeroVertices; j++) {
            nuevaMatriz[i][j] = matriz[i][j];
        }
    }

    for (int i = 0; i < capacidad; i++) {
        delete[] matriz[i];
    }
    delete[] matriz;
    delete[] vertices;

    vertices = nuevosVertices;
    matriz = nuevaMatriz;
    capacidad = nuevaCapacidad;
}

template <class T>
void grafoMatriz<T>::insertarVertice(T data) {
    if (buscarIndice(data) != -1) {
        return;
    }

    if (numeroVertices == capacidad) {
        if (capacidad > INT_MAX / 2) {
            throw overflow_error("Desbordamiento al intentar ampliar la capacidad.");
        }
        redimensionar(capacidad * 2);
    }

    vertices[numeroVertices] = data;
    for (int i = 0; i <= numeroVertices; i++) {
        matriz[numeroVertices][i] = 0;
        matriz[i][numeroVertices] = 0;
    }
    numeroVertices++;
}

template <class T>
void grafoMatriz<T>::insertarArista(T origen, T destino, int weight) {
    int u = buscarIndice(origen);
    int v = buscarIndice(destino);

    if (u == -1 || v == -1) {
        throw invalid_argument("Uno o ambos vertices no existen.");
    }

    validarIndice(u);
    validarIndice(v);

    matriz[u][v] = weight;
    if (!dirigido && u != v) {
        matriz[v][u] = weight;
    }
}

template <class T>
void grafoMatriz<T>::eliminarArista(T origen, T destino) {
    int u = buscarIndice(origen);
    int v = buscarIndice(destino);

    if (u == -1 || v == -1) {
        return;
    }

    validarIndice(u);
    validarIndice(v);

    matriz[u][v] = 0;
    if (!dirigido && u != v) {
        matriz[v][u] = 0;
    }
}

template <class T>
void grafoMatriz<T>::eliminarVertice(T data) {
    int idx = buscarIndice(data);
    if (idx == -1) {
        return;
    }

    validarIndice(idx);

    for (int i = idx; i < numeroVertices - 1; i++) {
        vertices[i] = vertices[i + 1];
    }

    for (int i = idx; i < numeroVertices - 1; i++) {
        for (int j = 0; j < numeroVertices; j++) {
            matriz[i][j] = matriz[i + 1][j];
        }
    }

    for (int i = 0; i < numeroVertices - 1; i++) {
        for (int j = idx; j < numeroVertices - 1; j++) {
            matriz[i][j] = matriz[i][j + 1];
        }
    }

    numeroVertices--;

    for (int i = 0; i < capacidad; i++) {
        matriz[numeroVertices][i] = 0;
        matriz[i][numeroVertices] = 0;
    }
}

template <class T>
void grafoMatriz<T>::mostrarGrafo() {
    if (numeroVertices == 0) {
        cout << "El grafo esta vacio." << endl;
        return;
    }

    cout << "Vertices: ";
    for (int i = 0; i < numeroVertices; i++) {
        cout << vertices[i] << (i + 1 < numeroVertices ? ", " : "\n");
    }

    cout << "Matriz de adyacencia:" << endl;
    for (int i = 0; i < numeroVertices; i++) {
        for (int j = 0; j < numeroVertices; j++) {
            cout << matriz[i][j] << (j + 1 < numeroVertices ? "\t" : "\n");
        }
    }
}

// trasladar funciones 
template <class T>
void grafoMatriz<T>::recorridoBFS(T inicio) {
    int s = buscarIndice(inicio);
    if (s == -1) {
        throw invalid_argument("El vertice inicial no existe.");
    }
    validarIndice(s);

    bool* visitado = new bool[numeroVertices];
    int* cola = new int[numeroVertices];
    for (int i = 0; i < numeroVertices; i++) {
        visitado[i] = false;
        cola[i] = 0;
    }

    int frente = 0;
    int finalCola = 0;
    visitado[s] = true;
    cola[finalCola++] = s;

    cout << "BFS desde " << vertices[s] << ": ";
    while (frente < finalCola) {
        int actual = cola[frente++];
        cout << vertices[actual] << " ";

        for (int j = 0; j < numeroVertices; j++) {
            if (matriz[actual][j] != 0 && !visitado[j]) {
                visitado[j] = true;
                cola[finalCola++] = j;
            }
        }
    }
    cout << endl;

    delete[] cola;
    delete[] visitado;
}

template <class T>
void grafoMatriz<T>::recorridoDFS(T inicio) {
    int s = buscarIndice(inicio);
    if (s == -1) {
        throw invalid_argument("El vertice inicial no existe.");
    }
    validarIndice(s);

    bool* visitado = new bool[numeroVertices];
    int* pila = new int[numeroVertices];
    for (int i = 0; i < numeroVertices; i++) {
        visitado[i] = false;
        pila[i] = 0;
    }

    int tope = 0;
    pila[tope++] = s;

    cout << "DFS desde " << vertices[s] << ": ";
    while (tope > 0) {
        int actual = pila[--tope];
        if (visitado[actual]) {
            continue;
        }
        visitado[actual] = true;
        cout << vertices[actual] << " ";

        for (int j = numeroVertices - 1; j >= 0; j--) {
            if (matriz[actual][j] != 0 && !visitado[j]) {
                pila[tope++] = j;
            }
        }
    }
    cout << endl;

    delete[] pila;
    delete[] visitado;
}

template <class T>
void grafoMatriz<T>::caminoMasCorto(T origen, T destino) {
    int s = buscarIndice(origen);
    int t = buscarIndice(destino);
    if (s == -1 || t == -1) {
        throw invalid_argument("Origen o destino no existe.");
    }
    validarIndice(s);
    validarIndice(t);

    int* dist = new int[numeroVertices];
    int* padre = new int[numeroVertices];
    bool* visitado = new bool[numeroVertices];

    for (int i = 0; i < numeroVertices; i++) {
        dist[i] = INT_MAX;
        padre[i] = -1;
        visitado[i] = false;
    }
    dist[s] = 0;

    for (int count = 0; count < numeroVertices; count++) {
        int u = -1;
        int menorDist = INT_MAX;

        for (int i = 0; i < numeroVertices; i++) {
            if (!visitado[i] && dist[i] < menorDist) {
                menorDist = dist[i];
                u = i;
            }
        }

        if (u == -1 || dist[u] == INT_MAX) {
            break;
        }
        visitado[u] = true;
        if (u == t) {
            break;
        }

        for (int v = 0; v < numeroVertices; v++) {
            int pesoArista = matriz[u][v];
            if (pesoArista != 0 && !visitado[v]) {
                if (pesoArista < 0) {
                    delete[] dist;
                    delete[] padre;
                    delete[] visitado;
                    throw invalid_argument("No se admiten pesos negativos en camino mas corto.");
                }
                int nuevaDist = sumaSegura(dist[u], pesoArista);
                if (nuevaDist < dist[v]) {
                    dist[v] = nuevaDist;
                    padre[v] = u;
                }
            }
        }
    }

    if (dist[t] == INT_MAX) {
        cout << "No existe camino entre " << vertices[s] << " y " << vertices[t] << "." << endl;
    } else {
        int* ruta = new int[numeroVertices];
        int cantRuta = 0;
        for (int curr = t; curr != -1; curr = padre[curr]) {
            ruta[cantRuta++] = curr;
            if (curr == s) {
                break;
            }
        }

        cout << "Camino mas corto (" << vertices[s] << " -> " << vertices[t]
             << ") | Costo: " << dist[t] << " | Ruta: ";
        for (int i = cantRuta - 1; i >= 0; i--) {
            cout << vertices[ruta[i]] << (i > 0 ? " -> " : "\n");
        }
        delete[] ruta;
    }

    delete[] dist;
    delete[] padre;
    delete[] visitado;
}

#endif