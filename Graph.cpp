#include "Graph.h"
#include <iostream>
#include <climits>

using namespace std;

Graph::Graph(int n, int m){
    this->n         = n;
    this->m         = m;
    this->edgeCount = 0;

    adjMatrix = new int*[n + 1];
    for(int i = 0; i <= n; i++){
        adjMatrix[i] = new int[n + 1];
        for(int j = 0; j <= n; j++){
            adjMatrix[i][j] = 0;
        }
    }

    vertices = new Vertex[n + 1];
    for(int i = 1; i <= n; i++){
        vertices[i].setIndex(i);
        vertices[i].setDegree(0);
    }

    // Allocate edge array
    edges = new Edge[m];
}

Graph::~Graph(){
    for(int i = 0; i <= n; i++){
        delete[] adjMatrix[i];
    }
    delete[] adjMatrix;
    delete[] vertices;
    delete[] edges;
}

void Graph::addEdge(int u, int v, int weight){
    adjMatrix[u][v] = weight;
    adjMatrix[v][u] = weight;

    // Update degrees
    vertices[u].setDegree(vertices[u].getDegree() + 1);
    vertices[v].setDegree(vertices[v].getDegree() + 1);

    // Store edge
    edges[edgeCount] = Edge(u, v);
    edges[edgeCount].setWeight(weight);
    edgeCount++;
}

void Graph::printAdjMatrix(){
    cout << "The adjacency matrix of G is:" << endl;
    for(int i = 1; i <= n; i++){
        for(int j = 1; j <= n; j++){
            if(j > 1) cout << " ";
            cout << adjMatrix[i][j];
        }
        cout << endl;
    }
}

void Graph::findAndPrintOddDegreeNodes(int* oddNodes, int& oddCount){
    oddCount = 0;
    for(int i = 1; i <= n; i++){
        if(vertices[i].getDegree() % 2 != 0){
            oddNodes[oddCount++] = i;
        }
    }

    cout << "The nodes with odd degrees in G are:" << endl;
    cout << "O = { ";
    for(int i = 0; i < oddCount; i++){
        if(i > 0) cout << " ";
        cout << oddNodes[i];
    }
    cout << " }" << endl;
}

void Graph::dijkstra(int src){
    for(int i = 1; i <= n; i++){
        vertices[i].resetDijkstra();
    }
    vertices[src].dist = 0;

    for(int iter = 0; iter < n; iter++){
        int u     = -1;
        int minD  = INT_MAX;
        for(int i = 1; i <= n; i++){
            if(!vertices[i].visited && vertices[i].dist < minD){
                minD = vertices[i].dist;
                u    = i;
            }
        }

        if(u == -1) break; // remaining vertices unreachable

        vertices[u].visited = true;

        for(int v = 1; v <= n; v++){
            if(adjMatrix[u][v] != 0 && !vertices[v].visited){
                int candidate = vertices[u].dist + adjMatrix[u][v];
                if(candidate < vertices[v].dist){
                    vertices[v].dist = candidate;
                    vertices[v].prev = u;
                }
            }
        }
    }
}

void Graph::printShortestPaths(int src){
    cout << "The shortest path lengths from Node " << src
         << " to all other nodes are:" << endl;
    for(int i = 1; i <= n; i++){
        cout << i << ": " << vertices[i].dist << endl;
    }
}

void Graph::runAll(){
    printAdjMatrix();

    int* oddNodes = new int[n];
    int  oddCount = 0;
    findAndPrintOddDegreeNodes(oddNodes, oddCount);

    for(int i = 0; i < oddCount; i++){
        dijkstra(oddNodes[i]);
        printShortestPaths(oddNodes[i]);
    }

    delete[] oddNodes;
}