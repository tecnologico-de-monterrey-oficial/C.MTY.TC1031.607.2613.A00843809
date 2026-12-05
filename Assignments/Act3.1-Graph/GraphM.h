#ifndef GraphM_h
#define GraphM_h

#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <limits>
#include <stdexcept>
#include "Edge.h"
using namespace std;

template <typename T>
class GraphM {
private:
    static constexpr int MAX = 8;
    static constexpr int INF = numeric_limits<int>::max();
    int matrix[MAX][MAX];
    T vertices[MAX];
    int size;
    int findVertex(T vertex) const;
    int buscar(T vertex) const;
    void dfsAux(int u, vector<bool>& visitado, vector<T>& orden) const;
    void dijkstraCalcular(int s, vector<int>& dist, vector<int>& prev) const;
public:
    GraphM();
    GraphM(vector<T> verts, vector< Edge<T> > arcos);
    void addVertex(T vertex);
    void addEdge(T source, T target, int weight);
    void addEdge(Edge<T> edge);
    void removeVertex(T vertex);
    void removeEdge(T source, T target);
    void removeEdge(Edge<T> edge);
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

// constructor
template <typename T>
GraphM<T>::GraphM() {
    for (int i = 0; i < MAX; i++) {
        vertices[i] = T();
        for (int j = 0; j < MAX; j++) {
            matrix[i][j] = 0;
        }
    }
    size = 0;
}

// constructor en base a una lista de vértices y una lista de arcos
template <typename T>
GraphM<T>::GraphM(vector<T> verts, vector< Edge<T> > arcos) {
    for (int i = 0; i < MAX; i++) {
        vertices[i] = T();
        for (int j = 0; j < MAX; j++) {
            matrix[i][j] = 0;
        }
    }
    size = 0;
    for (size_t i = 0; i < verts.size(); i++) addVertex(verts[i]);
    for (size_t i = 0; i < arcos.size(); i++) addEdge(arcos[i]);
}

// encuentra el vertice y regresa la posición
template <typename T>
int GraphM<T>::findVertex(T vertex) const {
    for (int i = 0; i < size; i++) {
        if (vertices[i] == vertex) {
            return i;
        }
    }
    return -1;
}

// igual que findVertex pero lanza excepción si no existe
template <typename T>
int GraphM<T>::buscar(T vertex) const {
    int i = findVertex(vertex);
    if (i == -1) {
        throw invalid_argument("El vertice no existe");
    }
    return i;
}

// agrega un vertice al grafo
template <typename T>
void GraphM<T>::addVertex(T vertex) {
    if (findVertex(vertex) != -1) {
        throw invalid_argument("El vertice ya existe");
    }
    // validamos que no este llena la matrix
    if (size < MAX) {
        // agrega al arreglo de vertices el vértice nuevo
        vertices[size] = vertex;
        // incrementar size
        size++;
    } else {
        throw out_of_range("La matriz ya esta llena");
    }
}

// agrega una arista (si ya existía, solo cambia el peso)
template <typename T>
void GraphM<T>::addEdge(T source, T target, int weight) {
    // valido que los vertices existan
    int sourceIndex = findVertex(source);
    int targetIndex = findVertex(target);
    if (sourceIndex != -1 && targetIndex != -1) {
        if (weight <= 0) {
            throw invalid_argument("El peso debe ser mayor a 0");
        }
        matrix[sourceIndex][targetIndex] = weight;
    } else {
        throw invalid_argument("La fuente o el destino no existen");
    }
}

template <typename T>
void GraphM<T>::addEdge(Edge<T> edge) {
    addEdge(edge.source, edge.target, edge.weight);
}

// elimina el vértice: se quita su fila y su columna, y los demás se recorren
template <typename T>
void GraphM<T>::removeVertex(T vertex) {
    int k = buscar(vertex);
    // recorro el arreglo de vértices
    for (int i = k; i < size - 1; i++) {
        vertices[i] = vertices[i + 1];
    }
    vertices[size - 1] = T();
    // subo las filas que estaban debajo de k
    for (int i = k; i < size - 1; i++) {
        for (int j = 0; j < size; j++) {
            matrix[i][j] = matrix[i + 1][j];
        }
    }
    // muevo a la izquierda las columnas que estaban a la derecha de k
    for (int i = 0; i < size - 1; i++) {
        for (int j = k; j < size - 1; j++) {
            matrix[i][j] = matrix[i][j + 1];
        }
    }
    // limpio la última fila y la última columna
    for (int i = 0; i < size; i++) {
        matrix[size - 1][i] = 0;
        matrix[i][size - 1] = 0;
    }
    size--;
}

// elimina una arista (pone 0 en la celda)
template <typename T>
void GraphM<T>::removeEdge(T source, T target) {
    int a = buscar(source);
    int b = buscar(target);
    if (matrix[a][b] == 0) {
        throw invalid_argument("El arco no existe");
    }
    matrix[a][b] = 0;
}

template <typename T>
void GraphM<T>::removeEdge(Edge<T> edge) {
    removeEdge(edge.source, edge.target);
}

// imprime la matriz de adyacencia
template <typename T>
void GraphM<T>::print() const {
    if (size == 0) {
        cout << "(grafo vacio)" << endl;
        return;
    }
    cout << "\t";
    for (int i = 0; i < size; i++) {
        cout << vertices[i] << "\t";
    }
    cout << endl;

    for (int i = 0; i < size; i++) {
        cout << vertices[i] << "\t";
        for (int j = 0; j < size; j++) {
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }
}

// BFS: recorrido a lo ancho con una cola
template <typename T>
vector<T> GraphM<T>::recorridoBFS(T start) const {
    int s = buscar(start);
    vector<bool> visitado(size, false);
    vector<T> orden;
    queue<int> cola;
    visitado[s] = true;
    cola.push(s);
    while (!cola.empty()) {
        int u = cola.front();
        cola.pop();
        orden.push_back(vertices[u]);
        // los vecinos de u son las columnas con peso distinto de 0 en la fila u
        for (int v = 0; v < size; v++) {
            if (matrix[u][v] != 0 && !visitado[v]) {
                visitado[v] = true;
                cola.push(v);
            }
        }
    }
    return orden;
}

template <typename T>
void GraphM<T>::BFS(T start) const {
    vector<T> orden = recorridoBFS(start);
    cout << "BFS desde " << start << ": ";
    for (size_t i = 0; i < orden.size(); i++) cout << orden[i] << " ";
    cout << endl;
}

// DFS: recorrido en profundidad (recursivo)
template <typename T>
void GraphM<T>::dfsAux(int u, vector<bool>& visitado, vector<T>& orden) const {
    visitado[u] = true;
    orden.push_back(vertices[u]);
    for (int v = 0; v < size; v++) {
        if (matrix[u][v] != 0 && !visitado[v]) {
            dfsAux(v, visitado, orden);
        }
    }
}

template <typename T>
vector<T> GraphM<T>::recorridoDFS(T start) const {
    int s = buscar(start);
    vector<bool> visitado(size, false);
    vector<T> orden;
    dfsAux(s, visitado, orden);
    return orden;
}

template <typename T>
void GraphM<T>::DFS(T start) const {
    vector<T> orden = recorridoDFS(start);
    cout << "DFS desde " << start << ": ";
    for (size_t i = 0; i < orden.size(); i++) cout << orden[i] << " ";
    cout << endl;
}

// Dijkstra sencillo O(V^2), sin priority_queue
template <typename T>
void GraphM<T>::dijkstraCalcular(int s, vector<int>& dist, vector<int>& prev) const {
    dist.assign(size, INF);
    prev.assign(size, -1);
    vector<bool> fijo(size, false);
    dist[s] = 0;
    for (int i = 0; i < size; i++) {
        // elijo el vértice no fijo con menor distancia conocida
        int u = -1;
        for (int j = 0; j < size; j++) {
            if (!fijo[j] && dist[j] != INF && (u == -1 || dist[j] < dist[u])) u = j;
        }
        if (u == -1) break;
        fijo[u] = true;
        // reviso la fila de u: si pasar por u sale más barato, actualizo
        for (int v = 0; v < size; v++) {
            if (matrix[u][v] != 0 && !fijo[v] && dist[u] + matrix[u][v] < dist[v]) {
                dist[v] = dist[u] + matrix[u][v];
                prev[v] = u;
            }
        }
    }
}

template <typename T>
vector<int> GraphM<T>::dijkstraDistancias(T start) const {
    int s = buscar(start);
    vector<int> dist, prev;
    dijkstraCalcular(s, dist, prev);
    for (size_t i = 0; i < dist.size(); i++) {
        if (dist[i] == INF) dist[i] = -1;
    }
    return dist;
}

template <typename T>
void GraphM<T>::dijkstra(T start) const {
    int s = buscar(start);
    vector<int> dist, prev;
    dijkstraCalcular(s, dist, prev);
    cout << "Caminos mas cortos desde " << start << ":" << endl;
    for (int j = 0; j < size; j++) {
        cout << "  " << start << " -> " << vertices[j] << ": ";
        if (dist[j] == INF) {
            cout << "inalcanzable" << endl;
            continue;
        }
        cout << "distancia " << dist[j] << ", camino: ";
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
int GraphM<T>::numVertices() const {
    return size;
}

template <typename T>
bool GraphM<T>::hasVertex(T vertex) const {
    return findVertex(vertex) != -1;
}

template <typename T>
bool GraphM<T>::hasEdge(T source, T target) const {
    int a = findVertex(source);
    int b = findVertex(target);
    if (a == -1 || b == -1) return false;
    return matrix[a][b] != 0;
}

#endif /* GraphM_h */