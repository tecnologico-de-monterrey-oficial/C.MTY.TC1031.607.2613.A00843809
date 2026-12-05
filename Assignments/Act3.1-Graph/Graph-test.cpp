#include <iostream>
#include "Graph.h"
using namespace std;

// Como Graph es dirigido, para un grafo no dirigido
// agregamos la arista en ambos sentidos
void addUndirectedEdge(Graph<string> &graph, string a, string b, int weight) {
    graph.addEdge(a, b, weight);
    graph.addEdge(b, a, weight);
}

int main() {
    Graph<string> graph;

    // Vertices
    graph.addVertex("Aeropuerto");
    graph.addVertex("Valle");
    graph.addVertex("Centro");
    graph.addVertex("Tec");
    graph.addVertex("Cumbres");
    graph.addVertex("San Pedro");
    graph.addVertex("Escobedo");
    graph.addVertex("Fundidora");

    // Aristas (el mismo grafo que en GraphM-test.cpp)
    addUndirectedEdge(graph, "Aeropuerto", "Centro", 32);
    addUndirectedEdge(graph, "Aeropuerto", "Fundidora", 25);
    addUndirectedEdge(graph, "Aeropuerto", "Escobedo", 30);
    addUndirectedEdge(graph, "Valle", "Centro", 17);
    addUndirectedEdge(graph, "Valle", "Tec", 14);
    addUndirectedEdge(graph, "Valle", "San Pedro", 6);
    addUndirectedEdge(graph, "Centro", "Tec", 38);
    addUndirectedEdge(graph, "Centro", "Fundidora", 10);
    addUndirectedEdge(graph, "Centro", "Escobedo", 25);
    addUndirectedEdge(graph, "Centro", "Cumbres", 22);
    addUndirectedEdge(graph, "Cumbres", "Escobedo", 20);
    addUndirectedEdge(graph, "Cumbres", "San Pedro", 25);
    addUndirectedEdge(graph, "Tec", "Fundidora", 15);

    cout << " Lista de adyacencia " << endl;
    graph.print();

    cout << endl << " Recorridos desde Aeropuerto " << endl;
    graph.BFS("Aeropuerto");
    graph.DFS("Aeropuerto");

    cout << endl << " Dijkstra desde Aeropuerto " << endl;
    graph.dijkstra("Aeropuerto");

    cout << endl << " removeEdge: quito Centro <-> Fundidora (los dos sentidos) " << endl;
    graph.removeEdge("Centro", "Fundidora");
    graph.removeEdge("Fundidora", "Centro");
    graph.dijkstra("Aeropuerto");

    cout << endl << " removeVertex: quito Tec " << endl;
    graph.removeVertex("Tec");
    graph.print();

    cout << endl << " Errores controlados " << endl;
    try {
        graph.addEdge("Valle", "Narnia", 5);
    } catch (const exception &e) {
        cout << "Error: " << e.what() << endl;
    }
    try {
        graph.BFS("Tec"); // ya no existe
    } catch (const exception &e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}
