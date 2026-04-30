#include "Vertex.h"
#include <climits>

Vertex::Vertex(){
    this->index   = -1;
    this->degree  = -1;
    this->dist    = INT_MAX;
    this->visited = false;
    this->prev    = -1;
}

int Vertex::getIndex(){
    return this->index;
}

int Vertex::getDegree(){
    return this->degree;
}

void Vertex::setIndex(int index){
    this->index = index;
}

void Vertex::setDegree(int deg){
    this->degree = deg;
}

void Vertex::resetDijkstra(){
    this->dist    = INT_MAX;
    this->visited = false;
    this->prev    = -1;
}