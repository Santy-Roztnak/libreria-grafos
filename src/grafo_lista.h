#ifndef GRAFO_LISTA_H
#define GRAFO_LISTA_H   
#include "node_lista.h"
#include "node_adyacente.h"

template <class T>
class grafoLista{
    private:
        NodeVertice<T>* head;
        int numeroVertices;
        bool dirigido;lo 

    public:
        grafoLista(bool dirigido){
            head = NULL;
            numeroVertices = 0;
            this->dirigido = dirigido;
        }
        
        void insertarVertice();
        void insertarArista();
        void eliminarVertice();
        void mostrarGrafo();

};
#endif
