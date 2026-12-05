#ifndef Ejemplo_h
#define Ejemplo_h

#include <string>
#include <vector>
#include "Edge.h"

using namespace std;

// Grafo de ejemplo
inline vector<string> verticesMty() {
    return {"Aeropuerto", "Valle", "Centro", "Tec", "Cumbres", "San Pedro", "Escobedo", "Fundidora"};
}

inline vector< Edge<string> > arcosMty() {
    const char* datos[][2] = {{"Aeropuerto", "Centro"}, {"Aeropuerto", "Fundidora"}, {"Aeropuerto", "Escobedo"},
                              {"Valle", "Centro"},      {"Valle", "Tec"},            {"Valle", "San Pedro"},
                              {"Centro", "Tec"},        {"Centro", "Fundidora"},     {"Centro", "Escobedo"},
                              {"Centro", "Cumbres"},    {"Cumbres", "Escobedo"},     {"Cumbres", "San Pedro"},
                              {"Tec", "Fundidora"}};
    int pesos[] = {32, 25, 30, 17, 14, 6, 38, 10, 25, 22, 20, 25, 15};
    vector< Edge<string> > arcos;
    for (int i = 0; i < 13; i++) {
        arcos.push_back(Edge<string>(datos[i][0], datos[i][1], pesos[i]));
        arcos.push_back(Edge<string>(datos[i][1], datos[i][0], pesos[i]));
    }
    return arcos;
}

#endif /* Ejemplo_h */
