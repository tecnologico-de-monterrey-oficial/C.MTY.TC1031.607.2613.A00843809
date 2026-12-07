

#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>
#include "Lector.h"
#include "Hash.h"
#include "Graph.h"
#include "HeapSort.h"

using namespace std;

int pasaron = 0;
int fallaron = 0;

void revisar(bool condicion, const string& nombre) {
    if (condicion) {
        pasaron++;
        cout << "  [OK]    " << nombre << endl;
    } else {
        fallaron++;
        cout << "  [FALLA] " << nombre << endl;
    }
}

// arma un CSV en memoria con el encabezado y las filas que le paso
ResultadoLectura leerTexto(const string& filas) {
    istringstream in("City A,City B,Time by train,Distance by train,Time by car,Distance by car\n" + filas);
    return leerConexiones(in);
}

void pruebasFilasInvalidas() {
    cout << "Filas invalidas" << endl;
    ResultadoLectura r = leerTexto(
        "A,B,1:00,100,1:10,110\n"   // válida
        "A,,1:00,100,1:10,110\n"    // ciudad vacía
        "A,C,,,1:10,110\n"          // sin datos de tren
        "A,C,1:00,100\n"            // faltan campos
        "A,C,1:75,100,1:10,110\n"   // minutos > 59
        "A,C,1:00,-5,1:10,110\n"    // distancia negativa
        "A,C,1:00,0,1:10,110\n"     // distancia 0
        "A,A,1:00,100,1:10,110\n"   // origen = destino
        "A,C,1:00,cien,1:10,110\n"  // distancia no numérica
        "A,C,0:00,100,1:10,110\n"   // tiempo 0
        "\n");                      // línea en blanco: no cuenta como fila
    revisar(r.filasLeidas == 10, "se leen 10 filas (la linea en blanco no cuenta)");
    revisar(r.validas.size() == 1, "solo 1 fila es valida");
    revisar(r.invalidas.size() == 9, "9 filas invalidas");
    revisar(r.invalidas[0].razon.find("vacio") != string::npos, "ciudad vacia -> campo vacio");
    revisar(r.invalidas[2].razon.find("4 campos") != string::npos, "fila corta -> tiene 4 campos");
    revisar(r.invalidas[3].razon.find("tiempo de tren invalido") != string::npos, "1:75 -> tiempo invalido");
    revisar(r.invalidas[4].razon.find("mayor a 0") != string::npos, "distancia -5 rechazada");
    revisar(r.invalidas[6].razon.find("misma ciudad") != string::npos, "A->A rechazada");
    revisar(r.invalidas[7].razon.find("no numerica") != string::npos, "distancia 'cien' rechazada");
    revisar(r.invalidas[0].linea == 3, "el numero de linea cuenta el encabezado");

    revisar(aMinutos("2:05") == 125, "aMinutos(\"2:05\") = 125");
    revisar(aMinutos("14:37") == 877, "aMinutos(\"14:37\") = 877");
    revisar(aMinutos("2:5") == -1, "aMinutos(\"2:5\") invalido");
    revisar(aMinutos(":30") == -1, "aMinutos(\":30\") invalido");

    ResultadoLectura vacio = leerTexto("");
    revisar(vacio.filasLeidas == 0 && vacio.validas.empty(), "archivo solo con encabezado -> 0 filas");

    ResultadoLectura windows = leerTexto("A,B,1:00,100,1:10,110\r\n");
    revisar(windows.validas.size() == 1 && windows.validas[0].autoKm == 110, "fin de linea \\r\\n se acepta");
}

void pruebasDuplicados() {
    cout << "Conexion duplicada" << endl;
    ResultadoLectura r = leerTexto(
        "A,B,1:00,100,1:10,110\n"
        "B,A,1:00,100,1:10,110\n"  // la de regreso NO es duplicado (el grafo es dirigido)
        "A,B,9:00,900,9:10,910\n"); // misma pareja A->B: duplicado
    revisar(r.validas.size() == 2, "A->B y B->A son distintas");
    revisar(r.invalidas.size() == 1 && r.invalidas[0].linea == 4, "el segundo A->B se reporta");
    revisar(r.validas[0].trenKm == 100, "se conserva el PRIMER A->B (100 km, no 900)");
}

void pruebasTablaHash() {
    cout << "Tabla hash" << endl;
    TablaHash t(7, false);
    revisar(t.insert("ab", 0), "insertar 'ab'");
    revisar(!t.insert("ab", 5), "insertar 'ab' otra vez regresa false");
    revisar(hashSumaAscii("ab", 7) == hashSumaAscii("ba", 7), "'ab' y 'ba' chocan (anagramas)");
    t.insert("ba", 1);
    Ciudad c;
    int sondeos;
    revisar(t.search("ba", c, sondeos) && c.id == 1 && sondeos == 2, "'ba' se encuentra en 2 sondeos");
    revisar(t.getColisiones() == 1, "1 colision");
    revisar(!t.search("Monterrey", c, sondeos) && sondeos >= 1, "ciudad no encontrada -> false");
    revisar(t.getId("Monterrey") == -1, "getId de ciudad inexistente = -1");

    TablaHash chica(3, false);
    chica.insert("a", 0);
    chica.insert("b", 1);
    chica.insert("c", 2);
    bool lanzo = false;
    try {
        chica.insert("d", 3);
    } catch (const out_of_range&) {
        lanzo = true;
    }
    revisar(lanzo, "tabla fija llena lanza out_of_range");

    TablaHash crece(31, true);
    for (int i = 0; i < 81; i++) crece.insert("ciudad" + to_string(i), i);
    revisar(crece.size() == 81 && crece.capacity() == 277, "con 81 datos crece 31 -> 67 -> 137 -> 277");
    revisar(crece.factorCarga() <= 0.5, "alfa queda <= 0.5");
    revisar(crece.getId("ciudad40") == 40, "despues del rehash se sigue encontrando todo");

    bool lanzoM = false;
    try {
        TablaHash mala(0);
    } catch (const invalid_argument&) {
        lanzoM = true;
    }
    revisar(lanzoM, "m = 0 lanza invalid_argument");
}

void pruebasGrafo() {
    cout << "Grafo con nodo aislado y ciudad no encontrada" << endl;
    //  A -> B (1)   A -> C (4)   B -> C (2)   C -> D (1)    X aislado
    Grafo g;
    g.addArco({"A", "B", 1, 10, 5, 50});
    g.addArco({"A", "C", 4, 40, 1, 10});
    g.addArco({"B", "C", 2, 20, 5, 50});
    g.addArco({"C", "D", 1, 10, 1, 10});
    g.addVertex("X");
    revisar(g.numVertices() == 5 && g.numArcos() == 4, "5 vertices y 4 arcos");
    revisar(g.gradoSalida("X") == 0, "X no tiene arcos");

    vector<string> bfs = g.BFS("A");
    revisar(bfs == vector<string>({"A", "B", "C", "D"}), "BFS desde A = A B C D (sin X)");
    vector<string> dfs = g.DFS("A");
    revisar(dfs == vector<string>({"A", "B", "C", "D"}), "DFS desde A = A B C D");
    revisar(g.BFS("X") == vector<string>({"X"}), "BFS desde X solo visita X");
    revisar(g.BFS("D") == vector<string>({"D"}), "dirigido: desde D no se llega a nadie");

    ResultadoDijkstra r = g.dijkstraHeap("A", TREN_TIEMPO);
    revisar(r.dist[g.idDe("C")] == 3, "tren/tiempo: A->C cuesta 3 (por B), no 4");
    revisar(g.camino(r, "D") == vector<string>({"A", "B", "C", "D"}), "camino A->D = A B C D");
    revisar(r.dist[g.idDe("X")] == -1, "X inalcanzable (-1)");
    revisar(g.camino(r, "X").empty(), "camino a X vacio");

    ResultadoDijkstra r2 = g.dijkstraHeap("A", AUTO_TIEMPO);
    revisar(g.camino(r2, "C") == vector<string>({"A", "C"}), "auto/tiempo cambia la ruta: A->C directo");

    bool igual = true;
    Criterio cs[4] = {TREN_TIEMPO, TREN_DISTANCIA, AUTO_TIEMPO, AUTO_DISTANCIA};
    for (int i = 0; i < 4; i++) {
        if (g.dijkstraHeap("A", cs[i]).dist != g.dijkstraSinHeap("A", cs[i]).dist) igual = false;
    }
    revisar(igual, "con heap y sin heap dan lo mismo en los 4 criterios");

    bool lanzoBFS = false;
    bool lanzoDij = false;
    try { g.BFS("Monterrey"); } catch (const invalid_argument&) { lanzoBFS = true; }
    try { g.dijkstraHeap("Monterrey", TREN_TIEMPO); } catch (const invalid_argument&) { lanzoDij = true; }
    revisar(lanzoBFS, "BFS desde ciudad inexistente lanza invalid_argument");
    revisar(lanzoDij, "Dijkstra desde ciudad inexistente lanza invalid_argument");
    revisar(!g.hasVertex("Monterrey"), "hasVertex(\"Monterrey\") = false");

    Grafo solo;
    solo.addVertex("Solo");
    ResultadoDijkstra rs = solo.dijkstraSinHeap("Solo", TREN_TIEMPO);
    revisar(rs.dist.size() == 1 && rs.dist[0] == 0, "grafo de 1 vertice: distancia a si mismo 0");
}

void pruebasOrdenamiento() {
    cout << "Ordenamiento (Heap Sort de clase)" << endl;
    vector<string> v = {"Madrid", "Berlin", "Zagreb", "Aberdeen", "Lyon"};
    revisar(heapSortAscendente(v) == vector<string>({"Aberdeen", "Berlin", "Lyon", "Madrid", "Zagreb"}),
            "heapSortAscendente ordena nombres");
    revisar(heapSortAscendente(vector<string>()).empty(), "lista vacia");
}

void pruebaCsvReal() {
    cout << "CSV real" << endl;
    try {
        ResultadoLectura r = leerArchivo("EuropeCities2026.csv");
        revisar(r.filasLeidas == 237, "237 filas leidas");
        revisar(r.validas.size() == 224, "224 validas");
        revisar(r.invalidas.size() == 13, "13 invalidas");
        Grafo g;
        g.construir(r.validas);
        revisar(g.numVertices() == 81, "81 ciudades");
        revisar(!g.hasVertex("Höfn") && !g.hasVertex("Geneva"), "ciudades solo de filas invalidas no entran");
        revisar(g.BFS("Madrid").size() == 81, "desde Madrid se alcanzan las 81");
        ResultadoDijkstra d = g.dijkstraHeap("Madrid", TREN_TIEMPO);
        revisar(d.dist[g.idDe("Berlin")] == 928, "Madrid->Berlin en tren: 928 min");
    } catch (const exception& e) {
        revisar(false, string("no se pudo leer el CSV: ") + e.what());
    }
    bool lanzo = false;
    try { leerArchivo("no_existe.csv"); } catch (const runtime_error&) { lanzo = true; }
    revisar(lanzo, "archivo inexistente lanza runtime_error");
}

int main() {
    pruebasFilasInvalidas();
    pruebasDuplicados();
    pruebasTablaHash();
    pruebasGrafo();
    pruebasOrdenamiento();
    pruebaCsvReal();
    cout << endl << "Pasaron " << pasaron << ", fallaron " << fallaron << endl;
    return fallaron == 0 ? 0 : 1;
}
