
#ifndef NODE_LISTA_H
#define NODE_LISTA_H

#include "node_adyacente.h"
#include <cstddef>

template <class T>
class NodeVertice {
    private:
        T data;
        NodeVertice<T>* next;
        NodeAdyacente<T>* adyacentes;

    public:
        NodeVertice(T data){
            this->data=data;
            next =  NULL;
            adyacentes = NULL;
        }

        T getData(){
            return data;
        }

        NodeVertice<T>* getNext() {
            return next;
        }

        NodeAdyacente<T>* getAdyacentes() {
            return adyacentes;
        }

        void setNext(NodeVertice<T>* next){
            this->next = next;
        }

        void setAdyacentes(NodeAdyacente<T>* adyacentes) {
            this->adyacentes = adyacentes;
        }

        ~NodeVertice() {
            NodeAdyacente<T>* current = adyacentes;

            while (current != NULL) {
                NodeAdyacente<T>* siguiente = current->getNext();
                delete current;
                current = siguiente;
            }
        }

};

#endif
