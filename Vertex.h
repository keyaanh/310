#ifndef VERTEX_H
#define VERTEX_H

#include <climits>

class Vertex{
    private:
       int index;
       int degree;
    public:
        // Fields for Dijkstra's algorithm
        int dist;
        bool visited;
        int prev;

        Vertex();
        int getIndex();
        int getDegree();
        void setIndex(int);
        void setDegree(int);
        void resetDijkstra();   
};

#endif