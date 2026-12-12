#ifndef RECORRIDOS_H
#define RECORRIDOS_H

#include "grafo_lista.h"
#include "grafo_matriz.h"

template <class T>
void listaBFS(grafoLista<T>& grafo, T inicio);

template <class T>
void listaDFS(grafoLista<T>& grafo, T inicio);

template <class T>
void caminoCorto_lista(grafoLista<T>& grafo, T origen, T destino);

template <class T>
void matrizBFS(grafoMatriz<T>& grafo, T inicio);

template <class T>
void matrizDFS(grafoMatriz<T>& grafo, T inicio);

template <class T>
void caminoMasCorto_matriz(grafoMatriz<T>& grafo, T origen, T destino);

#endif