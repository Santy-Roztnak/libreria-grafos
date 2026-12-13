#ifndef GRAFO_LISTA_H
#define GRAFO_LISTA_H   
#include "node_lista.h"
#include <cstddef>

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

        grafoLista(const grafoLista<T>& otro) = delete;
        grafoLista<T>& operator=(const grafoLista<T>& otro) = delete;

        NodeVertice<T>* getHead(){
            return head;
        }
        
        bool insertarVertice(T data);
        bool insertarArista(T VerticeOrigen , T VerticeDestino , double weight);
        bool eliminarVertice(T data);
        bool eliminarArista(T VerticeOrigen ,  T VerticeDestino);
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
