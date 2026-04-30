#include "Edge.h"
#include "Graph.h"
#include <iostream>

using namespace std;

int main(){

    // Load graph from std::cin
    int numOfVertices;
    int numOfEdges;

    if(!cin.eof()){
        cin >> numOfVertices;
        cin >> numOfEdges;
    }
    else{
        cout << "Input not found!" << endl;
        return 1;
    }

    // Build the graph
    Graph* g = new Graph(numOfVertices, numOfEdges);

    while(!cin.eof()){
        int startVert;
        int endVert;
        int weight;
        if(!(cin >> startVert >> endVert >> weight)) break;

        Edge* newEdge = new Edge(startVert, endVert);
        newEdge->setWeight(weight);

        // Load edge into the graph
        g->addEdge(startVert, endVert, weight);

        delete newEdge; 
    }

    g->runAll();

    delete g;
    return 0;
}