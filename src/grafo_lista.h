#ifndef GRAFO_LISTA_H
#define GRAFO_LISTA_H   
#include "node_lista.h"

template <class T>
class grafoLista{
    private:
        NodeVertice<T>* head;
        int numeroVertices;
        bool dirigido;

    public:
        grafoLista(bool dirigido){
            head = NULL;
            numeroVertices = 0;
            this -> dirigido = dirigido;
        }
        
        bool insertarVertice(T data);
        bool insertarArista(T VerticeOrigen , T VerticeDestino , double wheight);
        bool eliminarVertice(T data);
        void mostrarGrafo();

        ~grafoLista(){
            NodeVertice<T>* current = head;
            while(current != NULL){
                NodeVertice<T>* temp = current->getNext();
                delete current;
                current = temp;
            }

        }
};
#endif
