#ifndef Graph_h
#define Graph_h

#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <limits>
#include <stdexcept>
#include "Lector.h"
#include "Hash.h"
#include "MinHeap.h"

using namespace std;

// un arco dirigido: a qué vértice llega y sus 4 pesos (2 medios x 2 medidas)
struct Arco {
    int destino;
    int trenMin;
    int trenKm;
    int autoMin;
    int autoKm;
};

// qué peso usa Dijkstra
enum Criterio { TREN_TIEMPO, TREN_DISTANCIA, AUTO_TIEMPO, AUTO_DISTANCIA };

inline string nombreCriterio(Criterio c) {
    switch (c) {
        case TREN_TIEMPO: return "tren / tiempo (min)";
        case TREN_DISTANCIA: return "tren / distancia (km)";
        case AUTO_TIEMPO: return "auto / tiempo (min)";
        default: return "auto / distancia (km)";
    }
}

inline int pesoDe(const Arco& a, Criterio c) {
    switch (c) {
        case TREN_TIEMPO: return a.trenMin;
        case TREN_DISTANCIA: return a.trenKm;
        case AUTO_TIEMPO: return a.autoMin;
        default: return a.autoKm;
    }
}

// lo que mete Dijkstra al heap: (distancia conocida, vértice).
// cada vez que el heap compara dos Par se suma 1 al contador (lo uso en el experimento B.3)
static long long contadorComparaciones = 0;

struct Par {
    int dist;
    int nodo;
};

inline bool operator<(const Par& a, const Par& b) {
    contadorComparaciones++;
    if (a.dist != b.dist) return a.dist < b.dist;
    return a.nodo < b.nodo; // desempate fijo para que el resultado siempre sea igual
}

struct ResultadoDijkstra {
    vector<int> dist;  // -1 = inalcanzable
    vector<int> prev;  // vértice anterior en el camino (-1 si no hay)
    long long comparaciones = 0; // comparaciones para escoger el siguiente vértice
    long long relajaciones = 0;  // veces que se mejoró una distancia
    long long revisiones = 0;    // sin heap: casillas del arreglo revisadas al buscar el mínimo
                                 // con heap: veces que se sacó algo del heap (pop)
};

// grafo dirigido y ponderado con lista de adyacencias.
// los vértices son números 0..V-1; la tabla hash traduce nombre -> número en O(1) promedio
class Grafo {
private:
    static constexpr int INF = numeric_limits<int>::max();
    vector<string> vertices;
    vector< vector<Arco> > adj;
    TablaHash indice;

    void dfsAux(int u, vector<bool>& visitado, vector<int>& orden) const;
    int buscar(const string& nombre) const; // lanza excepción si no existe
public:
    Grafo() : indice(31, true) {}
    int addVertex(const string& nombre);      // regresa su id (si ya existía, el id que tenía)
    void addArco(const Conexion& c);          // crea los vértices si no existen
    void construir(const vector<Conexion>& conexiones);

    vector<string> BFS(const string& inicio) const;
    vector<string> DFS(const string& inicio) const;
    vector<int> nivelesBFS(const string& inicio) const; // nivel de cada vértice (-1 = no alcanzado)
    ResultadoDijkstra dijkstraHeap(const string& inicio, Criterio c) const;
    ResultadoDijkstra dijkstraSinHeap(const string& inicio, Criterio c) const;
    vector<string> camino(const ResultadoDijkstra& r, const string& destino) const;

    int numVertices() const { return static_cast<int>(vertices.size()); }
    int numArcos() const;
    int gradoSalida(const string& nombre) const { return static_cast<int>(adj[buscar(nombre)].size()); }
    bool hasVertex(const string& nombre) const { return indice.getId(nombre) != -1; }
    int idDe(const string& nombre) const { return indice.getId(nombre); }
    string nombreDe(int id) const { return vertices[id]; }
    const TablaHash& tabla() const { return indice; }
    const vector<string>& listaVertices() const { return vertices; }
};

inline int Grafo::buscar(const string& nombre) const {
    int id = indice.getId(nombre);
    if (id == -1) throw invalid_argument("La ciudad no existe: " + nombre);
    return id;
}

inline int Grafo::addVertex(const string& nombre) {
    int id = indice.getId(nombre);
    if (id != -1) return id;
    id = numVertices();
    vertices.push_back(nombre);
    adj.push_back(vector<Arco>());
    indice.insert(nombre, id);
    return id;
}

inline void Grafo::addArco(const Conexion& c) {
    int a = addVertex(c.origen);
    int b = addVertex(c.destino);
    adj[a].push_back({b, c.trenMin, c.trenKm, c.autoMin, c.autoKm});
}

inline void Grafo::construir(const vector<Conexion>& conexiones) {
    for (size_t i = 0; i < conexiones.size(); i++) addArco(conexiones[i]);
}

inline int Grafo::numArcos() const {
    int total = 0;
    for (size_t i = 0; i < adj.size(); i++) total += static_cast<int>(adj[i].size());
    return total;
}

// BFS: cola. visito por niveles: primero todos los vecinos, luego los vecinos de los vecinos...
inline vector<string> Grafo::BFS(const string& inicio) const {
    int s = buscar(inicio);
    vector<bool> visitado(numVertices(), false);
    vector<string> orden;
    queue<int> cola;
    visitado[s] = true;
    cola.push(s);
    while (!cola.empty()) {
        int u = cola.front();
        cola.pop();
        orden.push_back(vertices[u]);
        for (size_t k = 0; k < adj[u].size(); k++) {
            int v = adj[u][k].destino;
            if (!visitado[v]) {
                visitado[v] = true; // lo marco al meterlo para no meterlo 2 veces
                cola.push(v);
            }
        }
    }
    return orden;
}

inline vector<int> Grafo::nivelesBFS(const string& inicio) const {
    int s = buscar(inicio);
    vector<int> nivel(numVertices(), -1);
    queue<int> cola;
    nivel[s] = 0;
    cola.push(s);
    while (!cola.empty()) {
        int u = cola.front();
        cola.pop();
        for (size_t k = 0; k < adj[u].size(); k++) {
            int v = adj[u][k].destino;
            if (nivel[v] == -1) {
                nivel[v] = nivel[u] + 1;
                cola.push(v);
            }
        }
    }
    return nivel;
}

// DFS: recursivo. me meto por el primer vecino no visitado hasta el fondo y luego regreso
inline void Grafo::dfsAux(int u, vector<bool>& visitado, vector<int>& orden) const {
    visitado[u] = true;
    orden.push_back(u);
    for (size_t k = 0; k < adj[u].size(); k++) {
        int v = adj[u][k].destino;
        if (!visitado[v]) dfsAux(v, visitado, orden);
    }
}

inline vector<string> Grafo::DFS(const string& inicio) const {
    int s = buscar(inicio);
    vector<bool> visitado(numVertices(), false);
    vector<int> orden;
    dfsAux(s, visitado, orden);
    vector<string> nombres;
    for (size_t i = 0; i < orden.size(); i++) nombres.push_back(vertices[orden[i]]);
    return nombres;
}

// Dijkstra con MinHeap ("lazy"): cuando mejoro una distancia meto un Par nuevo al heap.
// los Pares viejos se quedan adentro, y cuando salen los ignoro porque ya están "fijos".
// O((V + E) log V)
inline ResultadoDijkstra Grafo::dijkstraHeap(const string& inicio, Criterio c) const {
    int s = buscar(inicio);
    int n = numVertices();
    vector<int> dist(n, INF);
    vector<int> prev(n, -1);
    vector<bool> fijo(n, false);
    ResultadoDijkstra r;
    contadorComparaciones = 0;

    MinHeap<Par> heap;
    dist[s] = 0;
    heap.push({0, s});
    while (!heap.empty()) {
        Par actual = heap.pop(); // el más cercano que queda
        r.revisiones++;
        int u = actual.nodo;
        if (fijo[u]) continue;   // era un Par viejo
        fijo[u] = true;
        for (size_t k = 0; k < adj[u].size(); k++) {
            int v = adj[u][k].destino;
            int w = pesoDe(adj[u][k], c);
            if (!fijo[v] && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                prev[v] = u;
                r.relajaciones++;
                heap.push({dist[v], v});
            }
        }
    }
    r.comparaciones = contadorComparaciones;
    for (int i = 0; i < n; i++) {
        if (dist[i] == INF) dist[i] = -1;
    }
    r.dist = dist;
    r.prev = prev;
    return r;
}

// Dijkstra sin heap (el de clase): en cada vuelta recorro TODO el arreglo para encontrar
// el no fijo con menor distancia. O(V^2)
inline ResultadoDijkstra Grafo::dijkstraSinHeap(const string& inicio, Criterio c) const {
    int s = buscar(inicio);
    int n = numVertices();
    vector<int> dist(n, INF);
    vector<int> prev(n, -1);
    vector<bool> fijo(n, false);
    ResultadoDijkstra r;
    dist[s] = 0;
    for (int i = 0; i < n; i++) {
        int u = -1;
        for (int j = 0; j < n; j++) {
            r.revisiones++;
            if (!fijo[j] && dist[j] != INF) {
                if (u != -1) r.comparaciones++; // comparo dist[j] contra el mejor hasta ahora
                if (u == -1 || dist[j] < dist[u] || (dist[j] == dist[u] && j < u)) u = j;
            }
        }
        if (u == -1) break; // los que quedan no se pueden alcanzar
        fijo[u] = true;
        for (size_t k = 0; k < adj[u].size(); k++) {
            int v = adj[u][k].destino;
            int w = pesoDe(adj[u][k], c);
            if (!fijo[v] && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                prev[v] = u;
                r.relajaciones++;
            }
        }
    }
    for (int i = 0; i < n; i++) {
        if (dist[i] == INF) dist[i] = -1;
    }
    r.dist = dist;
    r.prev = prev;
    return r;
}

// el camino se arma de atrás hacia adelante siguiendo prev. vacío si no hay camino
inline vector<string> Grafo::camino(const ResultadoDijkstra& r, const string& destino) const {
    int d = buscar(destino);
    vector<string> ruta;
    if (r.dist[d] == -1) return ruta;
    vector<int> alReves;
    for (int x = d; x != -1; x = r.prev[x]) alReves.push_back(x);
    for (int k = static_cast<int>(alReves.size()) - 1; k >= 0; k--) {
        ruta.push_back(vertices[alReves[k]]);
    }
    return ruta;
}

#endif /* Graph_h */
