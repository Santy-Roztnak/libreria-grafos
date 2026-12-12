#ifndef RECORRIDOS_H
#define RECORRIDOS_H
#include <cstddef>
#include "grafoLista.h"
#include "grafoMatriz.h"

//recorrido de listas
template <class T>
void listaBFS(grafoLista<T>& grafo, T inicio);

template <class T>
void listaDFS(grafoLista<T>& grafo, T inicio);

template <class T>
void caminoCorto_lista(grafoLista<T>& grafo, T inicio);

//recorrido de matriz 
template <class T>
void matrizBFS(grafoMatriz<T>&, T inicio);

template <class T>
void matrizDFS(grafoMatriz<T>&, T inicio);

template <class T>
void caminoMasCorto_matriz(grafoMatriz<T>&, T origen, T destino);

#endif