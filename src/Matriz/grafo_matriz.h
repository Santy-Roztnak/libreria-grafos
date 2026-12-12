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

		void validarIndice(int idx) const;
		void redimensionar(int nuevaCapacidad);
		int buscarIndice(const T& data) const;
		int sumaSegura(int a, int b) const;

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
		
		void insertarVertice(T data);
		void insertarArista(T origen, T destino, int weight = 1);
		void eliminarVertice(T data);
		void eliminarArista(T origen, T destino);
		void mostrarGrafo();
		
		int getNumeroVertices() const { return numeroVertices; }
		T getVertice(int idx) const {
    		validarIndice(idx);
    		return vertices[idx];
		}
		int getPeso(int u, int v) const {
		validarIndice(u);
		validarIndice(v);
		return matriz[u][v];
	}		
	
};

#endif