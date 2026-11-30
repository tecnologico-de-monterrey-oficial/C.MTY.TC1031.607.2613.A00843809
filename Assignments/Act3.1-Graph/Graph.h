#ifndef Graph_h
#define Graph_h

#include <iostream>
#include <vector>
#include "Edge.h"

using namespace std;

class Graph {
private:
    vector<string> vertices;
    vector< vector<Edge> > adjList;
public:
    Graph() {};
    int findVertex(string vertex);
    void addVertex(string vertex);
    void addEdge(Edge edge);
    void print();
};

int Graph::findVertex(string vertex) {
    for (int i=0; i<vertices.size(); i++) {
        if (vertices[i] == vertex) {
            return i;
        }
    }
    return -1;
}

void Graph::print() {
    for (int i=0; i<vertices.size(); i++) {
        cout << vertices[i] << " -> ";
        for (int j=0; j<adjList[i].size(); j++) {
            cout << adjList[i][j].target << "(" << adjList[i][j].weight << ") ";
        }
        cout << endl;
    }
}



#endif /* Graph_h */