#include "recorridos.h"
#include <climits>
#include <stdexcept>
#include <cstddef>
#include <iostream>
using namespace std;

template <class T>
void listaBFS(grafoLista<T>& grafo, T inicio){
    NodeVertice<T>* current = grafo.getHead();
    int cantidad = 0;

    while(current != NULL){
        cantidad++;
        current = current->getNext();
    }
    if(cantidad==0){
        return;
    }
    NodeVertice<T>** cola = new NodeVertice<T>* [cantidad];
    bool* visitado = new bool[cantidad];
    for(int i=0 ; i<cantidad ; i++){
        visitado[i]=false;
    }

    current = grafo.getHead();
    int indice = 0;
    while (current != NULL && current->getData() != inicio) {
        current = current->getNext();
        indice++;
    }

    if (current == NULL) {
        delete[] cola;
        delete[] visitado;
        return;
    }

    int frente = 0;
    int finalCola = 0;

    cola[finalCola++] = current;
    visitado[indice] = true;

    while (frente < finalCola) {
    current = cola[frente++];
        cout << current->getData() << " "
        NodeAdyacente<T>* adyacente = current->getAdyacentes();

        while (adyacente != NULL) {
            NodeVertice<T>* vecino = adyacente->getVertice();

            NodeVertice<T>* auxiliar = grafo.getHead();
            int posicion = 0;
            while (auxiliar != NULL && auxiliar != vecino) {
                auxiliar = auxiliar->getNext();
                posicion++;
            }

            if (auxiliar != NULL && !visitado[posicion]) {
                visitado[posicion] = true;
                cola[finalCola++] = vecino;
            }
            adyacente = adyacente->getNext();
        }
    }

    delete[] cola;
    delete[] visitado;
}

template <class T>
void listaDFS(grafoLista<T>& grafo, T inicio){
    NodeVertice<T>* current = grafo.getHead();
    while(current != NULL){
        cantidad++;
        current = current->getNext();
    }
    if(cantidad==0){
        return;
    }
    NodeVertice<T>** pila = new NodeVertice<T>* [cantidad];
    bool* visitado = new bool[cantidad];

    for (int i = 0; i < cantidad; i++) {
        visitado[i] = false;
    }
    int tope = 0;

    current = grafo.getHead();
    int indice;
    int indice = 0;
    while (actual != NULL && actual->getData() != inicio) {
        actual = actual->getNext();
        indice++;
    }

    if (actual == NULL) {
        delete[] pila;
        delete[] visitado;
        return;
    }

    int tope = 0;

    pila[tope++] = actual;
    visitado[indice] = true;

    while (tope > 0) {

        actual = pila[--tope];
        cout << actual->getData() << " ";
        NodeAdyacente<T>* adyacente = actual->getAdyacentes();

        while (adyacente != NULL) {

            NodeVertice<T>* vecino = adyacente->getVertice();
            NodeVertice<T>* auxiliar = grafo.getHead();
            int posicion = 0;

            while (auxiliar != NULL && auxiliar != vecino) {
                auxiliar = auxiliar->getNext();
                posicion++;
            }
            if (auxiliar != NULL && !visitado[posicion]) {
                visitado[posicion] = true;
                pila[tope++] = vecino;
            }
            adyacente = adyacente->getNext();
        }
    }

    delete[] pila;
    delete[] visitado;
}

template <class T>
void caminoCorto_lista(grafoLista<T>& grafo, T destino){
    NodeVertice<T>* current = grafo.getHead();
    int cantidad = 0;

    while (current != NULL) {
        cantidad++;
        current = current->getNext();
    }

    if (cantidad == 0) {
        cout<<"el grafo esta vacion" <<endl;
        return;
    }

    NodeVertice<T>** vertices = new NodeVertice<T>*[cantidad];
    int* distancia = new int[cantidad];
    int* padre = new int[cantidad];
    bool* visitado = new bool[cantidad];

    current = grafo.getHead();
    int inicio = -1, fin = -1;

    for (int i = 0; i < cantidad; i++) {
        vertices[i] = current;
        distancia[i] = INT_MAX;
        padre[i] = -1;
        visitado[i] = false;

        if (current->getData() == origen) inicio = i;
        if (current->getData() == destino) fin = i;
        current = current->getNext();
    }

    if (inicio == -1 || fin == -1) {
        cout << "Origen o destino inexistente." << endl;
    }
    else {
        
        for (int i = 0; i < cantidad; i++) {
            NodeAdyacente<T>* ady = vertices[i]->getAdyacentes();

            while (ady != NULL) {
                if (ady->getWeight() < 0) {
                    cout << " no admite pesos negativos." << endl;

                    delete[] vertices;
                    delete[] distancia;
                    delete[] padre;
                    delete[] visitado;
                    return;
                }
                ady = ady->getNext();
            }
        }

        distancia[indiceOrigen] = 0;
        for (int i = 0; i < cantidad; i++) {

            int u = -1;
            for (int j = 0; j < cantidad; j++) {
                if (!visitado[j] &&
                    (u == -1 || distancia[j] < distancia[u])) {
                    u = j;
                }
            }

            if (u == -1 || distancia[u] == INT_MAX) break;
            visitado[u] = true;
            if (u == indiceDestino) break;

            NodeAdyacente<T>* ady = vertices[u]->getAdyacentes();
            while (ady != NULL) {

                int v = 0;
                while (v < cantidad && vertices[v] != ady->getVertice()) {
                    v++;
                }
                int peso = ady->getWeight();

                if (v < cantidad && !visitado[v] &&
                    distancia[u] <= INT_MAX - peso &&
                    distancia[u] + peso < distancia[v]) {

                    distancia[v] = distancia[u] + peso;
                    padre[v] = u;
                }
                ady = ady->getNext();
            }
        }

        if (distancia[indiceDestino] == INT_MAX) {
            cout << "No existe camino." << endl;
        }
        else {
            int* ruta = new int[cantidad];
            int n = 0;

            for (int i = indiceDestino; i != -1 && n < cantidad;
                i = padre[i]) {
                ruta[n++] = i;
            }

            if (n == 0 || ruta[n - 1] != indiceOrigen) {
                cout << "No se pudo reconstruir el camino." << endl;
            }
            else {
                cout << "Camino: ";

                for (int i = n - 1; i >= 0; i--) {
                    cout << vertices[ruta[i]]->getData();

                    if (i > 0) cout << " -> ";
                }

                cout << "\npeso  " << distancia[indiceDestino] << endl;
            }
            delete[] ruta;
        }
    }

    delete[] vertices;
    delete[] distancia;
    delete[] padre;
    delete[] visitado;
}

//recorrido de matriz 
template <class T>
void matrizBFS(grafoMatriz<T>& grafo, T inicio) {

    int s = -1;
    for (int i = 0; i < grafo.numeroVertices; i++) {
        if (grafo.vertices[i] == inicio) {
            s = i;
            break;
        }
        
        if (s == -1) {
            throw invalid_argument("El vertice inicial no existe.");
        }

        bool* visitado = new bool[grafo.numeroVertices];
        int* cola = new int[grafo.numeroVertices];

        for (int i = 0; i < grafo.numeroVertices; i++) {
            visitado[i] = false;
            cola[i] = 0;
        }

        int frente = 0;
        int finalCola = 0
        visitado[s] = true;
        cola[finalCola++] = s;

        cout << "BFS desde " << grafo.vertices[s] << ": ";

        while (frente < finalCola) {
            int actual = cola[frente++];
            cout << grafo.vertices[actual] << " ";

            for (int j = 0; j < grafo.numeroVertices; j++) {
                if (grafo.matriz[actual][j] != 0 && !visitado[j]) {
                    visitado[j] = true;
                    cola[finalCola++] = j;
                }
            }
        }

        cout << endl;

        delete[] cola;
        delete[] visitado;
    }
} 

template <class T>
void matrizDFS(grafoMatriz<T>& grafo, T inicio) {
    int s = -1;

    for (int i = 0; i < grafo.numeroVertices; i++) {
        if (grafo.vertices[i] == inicio) {
            s = i;
            break;
        }
    }

    if (s == -1) {
        throw invalid_argument("El vertice inicial no existe.");
    }

    bool* visitado = new bool[grafo.numeroVertices];
    int* pila = new int[grafo.numeroVertices];

    for (int i = 0; i < grafo.numeroVertices; i++) {
        visitado[i] = false;
        pila[i] = 0;
    }

    int tope = 0;
    pila[tope++] = s;

    cout << "DFS desde " << grafo.vertices[s] << ": ";

    while (tope > 0) {
        int actual = pila[--tope];

        if (visitado[actual]) {
            continue;
        }

        visitado[actual] = true;
        cout << grafo.vertices[actual] << " ";

        for (int j = grafo.numeroVertices - 1; j >= 0; j--) {
            if (grafo.matriz[actual][j] != 0 && !visitado[j]) {
                pila[tope++] = j;
            }
        }
    }

    cout << endl;

    delete[] pila;
    delete[] visitado;
}

template <class T>
void caminoMasCorto_matriz(grafoMatriz<T>& grafo, T origen, T destino) {
    int s = -1;
    int t = -1;

    for (int i = 0; i < grafo.numeroVertices; i++) {
        if (grafo.vertices[i] == origen) {
            s = i;
        }
        if (grafo.vertices[i] == destino) {
            t = i;
        }
    }

    if (s == -1 || t == -1) {
        throw invalid_argument("Origen o destino no existe.");
    }

    int* dist = new int[grafo.numeroVertices];
    int* padre = new int[grafo.numeroVertices];
    bool* visitado = new bool[grafo.numeroVertices];

    for (int i = 0; i < grafo.numeroVertices; i++) {
        dist[i] = INT_MAX;
        padre[i] = -1;
        visitado[i] = false;
    }

    dist[s] = 0;

    for (int count = 0; count < grafo.numeroVertices; count++) {
        int u = -1;
        int menorDist = INT_MAX;

        for (int i = 0; i < grafo.numeroVertices; i++) {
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

        for (int v = 0; v < grafo.numeroVertices; v++) {
            int pesoArista = grafo.matriz[u][v];

            if (pesoArista != 0 && !visitado[v]) {
                if (pesoArista < 0) {
                    delete[] dist;
                    delete[] padre;
                    delete[] visitado;

                    throw invalid_argument("No se admiten pesos negativos en camino mas corto.");
                }

                if (dist[u] <= INT_MAX - pesoArista) {
                    int nuevaDist = dist[u] + pesoArista;

                    if (nuevaDist < dist[v]) {
                        dist[v] = nuevaDist;
                        padre[v] = u;
                    }
                }
            }
        }
    }

    if (dist[t] == INT_MAX) {
        cout << "No existe camino entre " << grafo.vertices[s]
             << " y " << grafo.vertices[t] << "." << endl;
    }
    else {
        int* ruta = new int[grafo.numeroVertices];
        int cantRuta = 0;

        for (int curr = t; curr != -1; curr = padre[curr]) {
            ruta[cantRuta++] = curr;

            if (curr == s) {
                break;
            }
        }

        cout << "Camino mas corto (" << grafo.vertices[s]
            << " -> " << grafo.vertices[t]
            << ") | Peso total: " << dist[t] << " | Ruta: ";

        for (int i = cantRuta - 1; i >= 0; i--) {
            cout << grafo.vertices[ruta[i]] << (i > 0 ? " -> " : "\n");
        }

        delete[] ruta;
    }

    delete[] dist;
    delete[] padre;
    delete[] visitado;
}