
#ifndef NODE_ADYACENTE_H
#define NODE_ADYACENTE_H


template <class T>
class NodeVertice;

template <class T>
class NodeAdyacente{
    private:
        NodeVertice<T>* vertice;
        int wheight;
        NodeAdyacente<T>* next;
        
    public:
        NodeAdyacente(NodeVertice<T>* vertice, int wheight){
            this->vertice = vertice;
            this->wheight = wheight;
            this->next = NULL;
        }

        NodeVertice<T>* getVertice(){
            return vertice;
        }

        int getWheight(){
            return wheight;
        }

        NodeAdyacente<T>* getNext(){
            return next;
        }

        void setNext(NodeAdyacente<T>* next){
            this->next = next;
        }
};

#endif
