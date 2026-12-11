#ifndef GRAFO_MATRIZ_H
#define GRAFO_MATRIZ_H
#include <iostream>
using namespace std;

template <class T>
class grafoMatriz {
	private:
		T* vertices;
		int** matriz;
		int numeroVertices;
		int capacidad;
		bool dirigido;
		
		void redimensionar(int nuevaCapacidad);
		int buscarIndice(T dato);

	public:
		grafoMatriz(bool dirigido, int capacidadInicial = 10) {
			this->dirigido = dirigido;
			this->numeroVertices = 0;
			this->capacidad = (capacidadInicial > 0) ? capacidadInicial : 10;
			
			vertices = new T[capacidad];
			matriz = new int*[capacidad];
			for (int i=0; i<capacidad; i++) {
				matriz[i] = new int[capacidad];
				for (int j=0; j<capacidad; j++) {
					matriz[i][j] = 0;
				}
			}
		}
		
		~grafoMatriz() {
			for (int i=0; i<capacidad; i++) {
				delete[] matriz[i];
			}
			delete[] matriz;
			delete[] vertices;
		}
		
		void insertarVertice(T dato);
		void insertarArista(T origen, T destino, int peso = 1);
		void eliminarVertice(T dato);
		void eliminarArtista(T dato, T destino);
		void mostrarGrafo();
};

#endif
