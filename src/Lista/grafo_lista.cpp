#include "grafo_lista.h"
#include <iostream>
#include <cstddef>
#include <climits >
using namespace std;

    template <class T>
    bool grafoLista<T>::insertarVertice(T data){
        if(numeroVertices == INT_MAX){
            return false; 
        }
        
        NodeVertice<T>* current = head;

        while(current!=NULL){
            if(current->getData()==data){
            return false;
            }

            current = current->getNext();
        }

        NodeVertice<T>* nuevo = new NodeVertice<T>(data);
        nuevo->setNext(head);
        head=nuevo;

        numeroVertices++;
        return true;
        
    }

    template<class T>
    bool grafoLista<T>::insertarArista(T VerticeOrigen , T VerticeDestino , double weight){
        NodeVertice<T>* origen = head;
        NodeVertice<T>* destino = head;

        while(origen != NULL && origen->getData() != VerticeOrigen){
            origen = origen->getNext();
        }

        while(destino != NULL && destino->getData() != VerticeDestino){
            destino = destino->getNext();
        }

        if(origen == NULL || destino == NULL){
            return false;
        }

        NodeAdyacente<T>* current = origen->getAdyacentes();
        while(current != NULL){
            if(current->getVertice() == destino){
                return false;
            }
            current = current->getNext();
        }

        if(!dirigido && origen != destino){
            current = destino->getAdyacentes();
            while(current!=NULL){
                if(current->getVertice()==origen){
                    return false;
                }
                current = current->getNext();
            }
        }

        NodeAdyacente<T>* nueva = new NodeAdyacente<T>(destino,weight);
        NodeAdyacente<T>* inverso = NULL;
        if(!dirigido && origen != destino){
            try{
                inverso = new NodeAdyacente<T>(origen , weight);
            }
            catch(...){
                delete nueva;
                throw;
            }
        }
        nueva->setNext(origen->getAdyacentes());
        origen->setAdyacentes(nueva);

        if(inverso != NULL){
            inverso->setNext(destino->getAdyacentes());
            destino->setAdyacentes(inverso);
        }

        return true;
    }

    template<class T>
    bool grafoLista<T>::eliminarVertice(T data){
        NodeVertice<T>* current = head;
        NodeVertice<T>* anterior = NULL;

        while (current != NULL && current->getData() != data) {
            anterior = current;
            current = current->getNext();
        }
        if(current == NULL){
            return false;
        }

        if(anterior == NULL){
            head =  current ->getNext();
        }

        else{
            anterior->setNext(current->getNext());
        }

        
        NodeVertice<T>* vertice = head;
        while (vertice != NULL) {
            NodeAdyacente<T>* adyacente = vertice->getAdyacentes();
            NodeAdyacente<T>* anteriorAdy = NULL;

            while (adyacente != NULL) {
                if (adyacente->getVertice() == current) {

                    NodeAdyacente<T>* temp = adyacente;
                    if (anteriorAdy == NULL) {
                        vertice->setAdyacentes(adyacente->getNext());
                    }
                    else {
                        anteriorAdy->setNext(adyacente->getNext());
                    }

                    adyacente = adyacente->getNext();
                    delete temp;
                }
                else {
                    anteriorAdy = adyacente;
                    adyacente = adyacente->getNext();
                }
            }

            vertice = vertice->getNext();
        }

        delete current;
        numeroVertices--;
        return true;

    }

    template<class T>
    bool grafoLista<T>::eliminarArista(T VerticeOrigen ,  T VerticeDestino){
        NodeVertice<T>* origen = head;
        NodeVertice<T>* destino = head;

        while(origen != NULL && origen->getData() != VerticeOrigen){
            origen = origen->getNext();
        }

        while(destino != NULL && destino->getData() != VerticeDestino){
            destino = destino->getNext();
        }

        if(origen == NULL || destino == NULL){
            return false;
        }

        NodeAdyacente<T>* current = origen->getAdyacentes();
        NodeAdyacente<T>* anterior = NULL; 

        while(current != NULL && current->getVertice() != destino){
            anterior = current;
            current = current->getNext();
        } 

        if(current == NULL){
            return false;
        }

        if(anterior == NULL){
            origen->setAdyacentes(current->getNext());
        }
        else{
            anterior->setNext(current->getNext());
        }
        delete current;

        if(!dirigido && origen !=destino){
            current =  destino->getAdyacentes();
            anterior = NULL;

            while(current != NULL && current->getVertice() != origen){
                anterior = current;
                current = current->getNext();
            }
            if(current != NULL){
                if(anterior == NULL){
                    destino->setAdyacentes(current->getNext());
                }
                else{
                    anterior->setNext(current->getNext());
                }
                delete current;
            }
        }
        return true; 
    }

    template<class T>
    void grafoLista<T>::mostrarGrafo(){
        NodeVertice<T>* current = head; 

        if(current == NULL){
            cout<<" el grafo esta vacio" <<endl;
            return;
        }

        while(current != NULL){
            cout<<" Vertice " << current->getData() << endl;
            NodeAdyacente<T>* adyacente = current->getAdyacentes();

            while (adyacente != NULL) {
                cout << " -> " << adyacente->getVertice()->getData()
                    << " (Peso: " << adyacente->getWeight() << ")";

                adyacente = adyacente->getNext();
            }

            cout << endl;
            current = current->getNext();
        }
    }

    