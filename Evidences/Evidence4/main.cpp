#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <chrono>
#include "Lector.h"
#include "Hash.h"
#include "Graph.h"
#include "HeapSort.h"

using namespace std;

string formatoHora(int minutos) {
    string mm = to_string(minutos % 60);
    if (mm.size() < 2) mm = "0" + mm;
    return to_string(minutos / 60) + ":" + mm;
}

string unir(const vector<string>& lista, const string& sep) {
    string s;
    for (size_t i = 0; i < lista.size(); i++) {
        if (i > 0) s += sep;
        s += lista[i];
    }
    return s;
}

void titulo(const string& t) {
    cout << endl << "==================================================" << endl;
    cout << t << endl;
    cout << "==================================================" << endl;
}

void buscarYMostrar(const TablaHash& t, const string& nombre) {
    Ciudad c;
    int sondeos;
    if (t.search(nombre, c, sondeos)) {
        cout << "  buscar(\"" << nombre << "\") -> encontrada, id = " << c.id
             << ", h = " << hashSumaAscii(nombre, t.capacity()) << ", sondeos = " << sondeos << endl;
    } else {
        cout << "  buscar(\"" << nombre << "\") -> NO encontrada, sondeos = " << sondeos << endl;
    }
}

int main(int argc, char* argv[]) {
    string ruta = (argc > 1) ? argv[1] : "EuropeCities2026.csv";
    string origen = (argc > 2) ? argv[2] : "Madrid";
    string destino = (argc > 3) ? argv[3] : "Berlin";

    // PARTE A
    titulo("PARTE A. Lectura, validacion y tabla hash");
    ResultadoLectura lectura;
    try {
        lectura = leerArchivo(ruta);
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
        return 1;
    }
    cout << "Filas leidas (sin encabezado): " << lectura.filasLeidas << endl;
    cout << "Filas validas: " << lectura.validas.size() << endl;
    cout << "Filas invalidas: " << lectura.invalidas.size() << endl;
    for (size_t i = 0; i < lectura.invalidas.size(); i++) {
        cout << "  linea " << setw(3) << lectura.invalidas[i].linea << ": "
             << lectura.invalidas[i].razon << "  [" << lectura.invalidas[i].texto << "]" << endl;
    }

    Grafo g;
    g.construir(lectura.validas);
    cout << endl << "Ciudades cargadas en la tabla hash: " << g.numVertices() << endl;
    g.tabla().stats();

    // listado ordenado con Heap Sort (visto en clase)
    vector<string> ordenadas = heapSortAscendente(g.listaVertices());
    cout << endl << "Ciudades en orden alfabetico (Heap Sort):" << endl << "  ";
    for (size_t i = 0; i < ordenadas.size(); i++) {
        cout << ordenadas[i] << (i + 1 < ordenadas.size() ? ", " : "\n");
        if ((i + 1) % 8 == 0 && i + 1 < ordenadas.size()) cout << endl << "  ";
    }

    cout << endl << "Busquedas por nombre (regresa la ciudad y los sondeos):" << endl;
    buscarYMostrar(g.tabla(), origen);
    buscarYMostrar(g.tabla(), destino);
    buscarYMostrar(g.tabla(), "Höfn");      // solo aparece en filas invalidas
    buscarYMostrar(g.tabla(), "Monterrey"); // no existe

    if (!g.hasVertex(origen) || !g.hasVertex(destino)) {
        cout << "Error: el origen o el destino no estan en el grafo." << endl;
        return 1;
    }

    // PARTE B, OPCIÓN 2
    titulo("PARTE B. Grafo dirigido y ponderado (lista de adyacencias)");
    cout << "Vertices: " << g.numVertices() << ", arcos: " << g.numArcos() << endl;

    titulo("OPCION 2. Recorridos desde " + origen);
    vector<string> bfs = g.BFS(origen);
    vector<int> nivel = g.nivelesBFS(origen);
    cout << "BFS (" << bfs.size() << " ciudades):" << endl;
    int nivelActual = -1;
    for (size_t i = 0; i < bfs.size(); i++) {
        int nv = nivel[g.idDe(bfs[i])];
        if (nv != nivelActual) {
            nivelActual = nv;
            cout << endl << "  nivel " << nv << ": ";
        } else {
            cout << ", ";
        }
        cout << bfs[i];
    }
    cout << endl;
    vector<string> dfs = g.DFS(origen);
    cout << endl << "DFS (" << dfs.size() << " ciudades):" << endl << "  " << unir(dfs, ", ") << endl;

    // PARTE B, OPCIÓN 3
    titulo("OPCION 3. Dijkstra " + origen + " -> " + destino);
    Criterio criterios[4] = {TREN_TIEMPO, TREN_DISTANCIA, AUTO_TIEMPO, AUTO_DISTANCIA};
    for (int c = 0; c < 4; c++) {
        ResultadoDijkstra r = g.dijkstraHeap(origen, criterios[c]);
        ResultadoDijkstra r2 = g.dijkstraSinHeap(origen, criterios[c]);
        int d = g.idDe(destino);
        cout << nombreCriterio(criterios[c]) << ":" << endl;
        if (r.dist[d] == -1) {
            cout << "  inalcanzable" << endl;
        } else {
            bool esTiempo = (criterios[c] == TREN_TIEMPO || criterios[c] == AUTO_TIEMPO);
            cout << "  costo = " << r.dist[d];
            if (esTiempo) cout << " min (" << formatoHora(r.dist[d]) << ")";
            else cout << " km";
            cout << endl << "  ruta  = " << unir(g.camino(r, destino), " -> ") << endl;
        }
        cout << "  con heap y sin heap dan las mismas distancias: "
             << (r.dist == r2.dist ? "si" : "NO") << endl;
    }

    // B.3 EXPERIMENTO
    titulo("B.3 EXPERIMENTO 1. Dijkstra con heap vs sin heap");
    cout << "V = " << g.numVertices() << ", E = " << g.numArcos() << endl;
    cout << left << setw(24) << "criterio" << right << setw(12) << "comp.heap" << setw(10) << "pops"
         << setw(14) << "comp.sinHeap" << setw(12) << "revisiones" << setw(10) << "us heap"
         << setw(12) << "us sinHeap" << endl;
    const int REPS = 2000;
    for (int c = 0; c < 4; c++) {
        ResultadoDijkstra rh = g.dijkstraHeap(origen, criterios[c]);
        ResultadoDijkstra rs = g.dijkstraSinHeap(origen, criterios[c]);

        auto t0 = chrono::steady_clock::now();
        long long basura = 0; // para que el compilador no se salte las llamadas
        for (int k = 0; k < REPS; k++) basura += g.dijkstraHeap(origen, criterios[c]).dist[0];
        auto t1 = chrono::steady_clock::now();
        for (int k = 0; k < REPS; k++) basura += g.dijkstraSinHeap(origen, criterios[c]).dist[0];
        auto t2 = chrono::steady_clock::now();
        double usHeap = chrono::duration<double, micro>(t1 - t0).count() / REPS;
        double usSin = chrono::duration<double, micro>(t2 - t1).count() / REPS;

        cout << left << setw(24) << nombreCriterio(criterios[c]) << right
             << setw(12) << rh.comparaciones << setw(10) << rh.revisiones
             << setw(14) << rs.comparaciones << setw(12) << rs.revisiones
             << fixed << setprecision(2) << setw(10) << usHeap << setw(12) << usSin;
        if (basura == -1) cout << "*"; // nunca pasa
        cout << endl;
    }
    cout << "comp. = comparaciones de distancias; revisiones = casillas recorridas buscando el minimo" << endl;
    cout << "(us = microsegundos promedio por ejecucion, " << REPS << " repeticiones)" << endl;

    titulo("B.3 EXPERIMENTO 2. Tamano de la tabla hash (m fijo, sin crecer)");
    int tamanos[5] = {31, 89, 163, 277, 557};
    cout << setw(6) << "m" << setw(8) << "alfa" << setw(12) << "colisiones"
         << setw(10) << "bloque" << setw(16) << "sondeos prom." << endl;
    for (int t = 0; t < 5; t++) {
        TablaHash fija(tamanos[t], false);
        try {
            for (int i = 0; i < g.numVertices(); i++) fija.insert(g.nombreDe(i), i);
            cout << setw(6) << tamanos[t] << setw(8) << setprecision(2) << fija.factorCarga()
                 << setw(12) << fija.getColisiones() << setw(10) << fija.bloqueMasLargo()
                 << setw(16) << setprecision(3) << fija.promedioExito() << endl;
        } catch (const exception& e) {
            cout << setw(6) << tamanos[t] << "  -> " << e.what()
                 << " despues de meter " << fija.size() << " ciudades" << endl;
        }
    }
    return 0;
}
