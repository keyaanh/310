#ifndef GRAPH_H
#define GRAPH_H

#include "Vertex.h"
#include "Edge.h"

class Graph{
    private:
        int n;           
        int m;           
        int** adjMatrix; //(1-indexed, size [n+1][n+1])
        Vertex* vertices;// vertex array
        Edge* edges;     // edge array
        int edgeCount;   //  track how many edges

    public:
        Graph(int n, int m);
        ~Graph();

        void addEdge(int u, int v, int weight);

        // Output Part 1
        void printAdjMatrix();

        // Output Part 2 
        void findAndPrintOddDegreeNodes(int* oddNodes, int& oddCount);

        // Output Part 3
        void dijkstra(int src);
        void printShortestPaths(int src);

        // Driver runs all three parts
        void runAll();
};

#endif