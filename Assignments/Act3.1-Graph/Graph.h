#ifndef Graph_h
#define Graph_h

#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <stdexcept>
#include "Edge.h"

using namespace std;

template <typename T>
class Graph {
private:
    vector<T> vertices;
    vector< vector< Edge<T> > > adjList;
    static constexpr int INF = numeric_limits<int>::max();

    int buscar(T vertex) const;
    void dfsAux(int u, vector<bool>& visitado, vector<T>& orden) const;
    void dijkstraCalcular(int s, vector<int>& dist, vector<int>& prev) const;
public:
    Graph() {};
    Graph(vector<T> verts, vector< Edge<T> > arcos);
    int findVertex(T vertex) const;
    void addVertex(T vertex);
    void addEdge(Edge<T> edge);
    void addEdge(T source, T target, int weight);
    void removeVertex(T vertex);
    void removeEdge(Edge<T> edge);
    void removeEdge(T source, T target);
    void print() const;
    void BFS(T start) const;
    void DFS(T start) const;
    void dijkstra(T start) const;

    // auxiliares (para el menú y las pruebas)
    vector<T> recorridoBFS(T start) const;
    vector<T> recorridoDFS(T start) const;
    vector<int> dijkstraDistancias(T start) const; // -1 = inalcanzable
    int numVertices() const;
    bool hasVertex(T vertex) const;
    bool hasEdge(T source, T target) const;
};

// constructor en base a una lista de vértices y una lista de arcos
template <typename T>
Graph<T>::Graph(vector<T> verts, vector< Edge<T> > arcos) {
    for (size_t i = 0; i < verts.size(); i++) addVertex(verts[i]);
    for (size_t i = 0; i < arcos.size(); i++) addEdge(arcos[i]);
}

// regresa la posición del vértice o -1 si no existe
template <typename T>
int Graph<T>::findVertex(T vertex) const {
    for (int i = 0; i < static_cast<int>(vertices.size()); i++) {
        if (vertices[i] == vertex) {
            return i;
        }
    }
    return -1;
}

// igual que findVertex pero lanza excepción si no existe
template <typename T>
int Graph<T>::buscar(T vertex) const {
    int i = findVertex(vertex);
    if (i == -1) {
        throw invalid_argument("El vertice no existe");
    }
    return i;
}

// agrega un vértice sin arcos
template <typename T>
void Graph<T>::addVertex(T vertex) {
    if (findVertex(vertex) != -1) {
        throw invalid_argument("El vertice ya existe");
    }
    vertices.push_back(vertex);
    adjList.push_back(vector< Edge<T> >());
}

// agrega un arco (si ya existía, solo le cambia el peso)
template <typename T>
void Graph<T>::addEdge(Edge<T> edge) {
    int a = findVertex(edge.source);
    int b = findVertex(edge.target);
    if (a == -1 || b == -1) {
        throw invalid_argument("La fuente o el destino no existen");
    }
    if (edge.weight <= 0) {
        throw invalid_argument("El peso debe ser mayor a 0");
    }
    for (size_t k = 0; k < adjList[a].size(); k++) {
        if (adjList[a][k].target == edge.target) {
            adjList[a][k].weight = edge.weight;
            return;
        }
    }
    adjList[a].push_back(edge);
}

template <typename T>
void Graph<T>::addEdge(T source, T target, int weight) {
    addEdge(Edge<T>(source, target, weight));
}

// elimina el vértice y todos los arcos que lo tocan (los que salen y los que llegan)
template <typename T>
void Graph<T>::removeVertex(T vertex) {
    int k = buscar(vertex);
    // al borrar su lista se van los arcos que salen de él
    vertices.erase(vertices.begin() + k);
    adjList.erase(adjList.begin() + k);
    // ahora quito de las demás listas los arcos que llegaban a él
    for (size_t i = 0; i < adjList.size(); i++) {
        vector< Edge<T> > nueva;
        for (size_t j = 0; j < adjList[i].size(); j++) {
            if (!(adjList[i][j].target == vertex)) {
                nueva.push_back(adjList[i][j]);
            }
        }
        adjList[i] = nueva;
    }
}

// elimina un arco (el peso no importa para encontrarlo)
template <typename T>
void Graph<T>::removeEdge(Edge<T> edge) {
    int a = buscar(edge.source);
    buscar(edge.target);
    for (size_t k = 0; k < adjList[a].size(); k++) {
        if (adjList[a][k].target == edge.target) {
            adjList[a].erase(adjList[a].begin() + k);
            return;
        }
    }
    throw invalid_argument("El arco no existe");
}

template <typename T>
void Graph<T>::removeEdge(T source, T target) {
    removeEdge(Edge<T>(source, target));
}

template <typename T>
void Graph<T>::print() const {
    if (vertices.empty()) {
        cout << "(grafo vacio)" << endl;
        return;
    }
    for (size_t i = 0; i < vertices.size(); i++) {
        cout << vertices[i] << " -> ";
        for (size_t j = 0; j < adjList[i].size(); j++) {
            cout << adjList[i][j].target << "(" << adjList[i][j].weight << ") ";
        }
        cout << endl;
    }
}

// BFS: recorrido a lo ancho con una cola
template <typename T>
vector<T> Graph<T>::recorridoBFS(T start) const {
    int s = buscar(start);
    vector<bool> visitado(vertices.size(), false);
    vector<T> orden;
    queue<int> cola;
    visitado[s] = true;
    cola.push(s);
    while (!cola.empty()) {
        int u = cola.front();
        cola.pop();
        orden.push_back(vertices[u]);
        for (size_t k = 0; k < adjList[u].size(); k++) {
            int v = findVertex(adjList[u][k].target);
            if (!visitado[v]) {
                visitado[v] = true; // lo marco al meterlo a la cola para no meterlo 2 veces
                cola.push(v);
            }
        }
    }
    return orden;
}

template <typename T>
void Graph<T>::BFS(T start) const {
    vector<T> orden = recorridoBFS(start);
    cout << "BFS desde " << start << ": ";
    for (size_t i = 0; i < orden.size(); i++) cout << orden[i] << " ";
    cout << endl;
}

// DFS: recorrido en profundidad (recursivo)
template <typename T>
void Graph<T>::dfsAux(int u, vector<bool>& visitado, vector<T>& orden) const {
    visitado[u] = true;
    orden.push_back(vertices[u]);
    for (size_t k = 0; k < adjList[u].size(); k++) {
        int v = findVertex(adjList[u][k].target);
        if (!visitado[v]) {
            dfsAux(v, visitado, orden);
        }
    }
}

template <typename T>
vector<T> Graph<T>::recorridoDFS(T start) const {
    int s = buscar(start);
    vector<bool> visitado(vertices.size(), false);
    vector<T> orden;
    dfsAux(s, visitado, orden);
    return orden;
}

template <typename T>
void Graph<T>::DFS(T start) const {
    vector<T> orden = recorridoDFS(start);
    cout << "DFS desde " << start << ": ";
    for (size_t i = 0; i < orden.size(); i++) cout << orden[i] << " ";
    cout << endl;
}

// Dijkstra sencillo O(V^2), sin priority_queue.
// dist[i] = mejor distancia conocida de s a i; prev[i] = vértice anterior en el camino
template <typename T>
void Graph<T>::dijkstraCalcular(int s, vector<int>& dist, vector<int>& prev) const {
    int n = static_cast<int>(vertices.size());
    dist.assign(n, INF);
    prev.assign(n, -1);
    vector<bool> fijo(n, false);
    dist[s] = 0;
    for (int i = 0; i < n; i++) {
        // elijo el vértice no fijo con menor distancia conocida
        int u = -1;
        for (int j = 0; j < n; j++) {
            if (!fijo[j] && dist[j] != INF && (u == -1 || dist[j] < dist[u])) u = j;
        }
        if (u == -1) break; // los que quedan no se pueden alcanzar
        fijo[u] = true;
        // reviso los arcos que salen de u: si pasar por u sale más barato, actualizo
        for (size_t k = 0; k < adjList[u].size(); k++) {
            int v = findVertex(adjList[u][k].target);
            int w = adjList[u][k].weight;
            if (!fijo[v] && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                prev[v] = u;
            }
        }
    }
}

template <typename T>
vector<int> Graph<T>::dijkstraDistancias(T start) const {
    int s = buscar(start);
    vector<int> dist, prev;
    dijkstraCalcular(s, dist, prev);
    for (size_t i = 0; i < dist.size(); i++) {
        if (dist[i] == INF) dist[i] = -1;
    }
    return dist;
}

// imprime la distancia y el camino desde 'start' hacia todos los demás vértices
template <typename T>
void Graph<T>::dijkstra(T start) const {
    int s = buscar(start);
    vector<int> dist, prev;
    dijkstraCalcular(s, dist, prev);
    cout << "Caminos mas cortos desde " << start << ":" << endl;
    for (int j = 0; j < static_cast<int>(vertices.size()); j++) {
        cout << "  " << start << " -> " << vertices[j] << ": ";
        if (dist[j] == INF) {
            cout << "inalcanzable" << endl;
            continue;
        }
        cout << "distancia " << dist[j] << ", camino: ";
        // el camino se arma de atrás hacia adelante siguiendo prev
        vector<int> camino;
        for (int x = j; x != -1; x = prev[x]) camino.push_back(x);
        for (int k = static_cast<int>(camino.size()) - 1; k >= 0; k--) {
            cout << vertices[camino[k]];
            if (k > 0) cout << " -> ";
        }
        cout << endl;
    }
}

template <typename T>
int Graph<T>::numVertices() const {
    return static_cast<int>(vertices.size());
}

template <typename T>
bool Graph<T>::hasVertex(T vertex) const {
    return findVertex(vertex) != -1;
}

template <typename T>
bool Graph<T>::hasEdge(T source, T target) const {
    int a = findVertex(source);
    if (a == -1 || findVertex(target) == -1) return false;
    for (size_t k = 0; k < adjList[a].size(); k++) {
        if (adjList[a][k].target == target) return true;
    }
    return false;
}

#endif /* Graph_h */