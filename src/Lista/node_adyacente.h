
#ifndef NODE_ADYACENTE_H
#define NODE_ADYACENTE_H
#include <cstddef>

template <class T>
class NodeVertice;

template <class T>
class NodeAdyacente{
    private:
        NodeVertice<T>* vertice;
        double weight;
        NodeAdyacente<T>* next;
        
    public:
        NodeAdyacente(NodeVertice<T>* vertice, double weight){
            this->vertice = vertice;
            this->weight = weight;
            this->next = NULL;
        }

        NodeVertice<T>* getVertice(){
            return vertice;
        }

        double getWeight(){
            return weight;
        }

        NodeAdyacente<T>* getNext(){
            return next;
        }

        void setNext(NodeAdyacente<T>* next){
            this->next = next;
        }
};

#endif
