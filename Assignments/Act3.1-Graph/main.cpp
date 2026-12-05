// Act 3.1 - Grafos
// Menú para probar Graph (lista de adyacencia) y GraphM (matriz de adyacencia)
// Los vértices son string, pero las clases sirven para cualquier tipo (template).
// Los grafos son dirigidos para uno no dirigido se agrega el arco de regreso.
#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <cstdlib>
#include "Graph.h"
#include "GraphM.h"
#include "Ejemplo.h"

using namespace std;

// lectura de datos con validación 
void terminarSiFinDeEntrada() {
    if (cin.eof()) {
        cout << endl << "Fin de la entrada. Adios" << endl;
        exit(0);
    }
}

int leerEntero(const string& mensaje) {
    int valor;
    cout << mensaje;
    while (!(cin >> valor)) {
        terminarSiFinDeEntrada();
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Entrada invalida, intenta de nuevo: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return valor;
}

// lee una línea completa (así se aceptan nombres con espacio, como "San Pedro")
string leerTexto(const string& mensaje) {
    string texto;
    cout << mensaje;
    while (true) {
        getline(cin, texto);
        terminarSiFinDeEntrada();
        if (!texto.empty()) return texto;
        cout << "No puede estar vacio, intenta de nuevo: ";
    }
}

bool leerSiNo(const string& mensaje) {
    string r = leerTexto(mensaje);
    return r == "s" || r == "S" || r == "si" || r == "SI" || r == "Si";
}

// las operaciones son iguales para Graph y GraphM, así que uso una plantilla
// G puede ser Graph<string> o GraphM<string>
template <typename G>
void ejecutar(G& g, int op) {
    try {
        switch (op) {
            case 2: {
                string v = leerTexto("Nombre del vertice: ");
                g.addVertex(v);
                cout << "Vertice agregado." << endl;
                break;
            }
            case 3: {
                string a = leerTexto("Vertice origen: ");
                string b = leerTexto("Vertice destino: ");
                int peso = leerEntero("Peso del arco (mayor a 0): ");
                g.addEdge(Edge<string>(a, b, peso));
                if (leerSiNo("Agregar tambien el arco de regreso? (s/n): ")) {
                    g.addEdge(Edge<string>(b, a, peso));
                }
                cout << "Arco agregado." << endl;
                break;
            }
            case 4: {
                string v = leerTexto("Vertice a eliminar: ");
                g.removeVertex(v);
                cout << "Vertice eliminado (y sus arcos)." << endl;
                break;
            }
            case 5: {
                string a = leerTexto("Vertice origen: ");
                string b = leerTexto("Vertice destino: ");
                g.removeEdge(Edge<string>(a, b));
                cout << "Arco eliminado." << endl;
                break;
            }
            case 6:
                g.print();
                break;
            case 7:
                g.BFS(leerTexto("Vertice inicial: "));
                break;
            case 8:
                g.DFS(leerTexto("Vertice inicial: "));
                break;
            case 9:
                g.dijkstra(leerTexto("Vertice inicial: "));
                break;
            default:
                break;
        }
    } catch (const exception& e) {
        // las clases lanzan excepción si algo no es válido (vértice que no existe, etc.)
        cout << "Error: " << e.what() << endl;
    }
}

int main() {
    Graph<string> lista;
    GraphM<string> matriz;
    bool usaLista = true;
    int op = -1;

    while (op != 0) {
        cout << "Estructura activa: " << (usaLista ? "Lista de adyacencia (Graph)" : "Matriz de adyacencia (GraphM)")
             << " | vertices: " << (usaLista ? lista.numVertices() : matriz.numVertices()) << endl;
        cout << " 1. Cambiar estructura (Lista <-> Matriz)" << endl;
        cout << " 2. Agregar vertice" << endl;
        cout << " 3. Agregar arco" << endl;
        cout << " 4. Eliminar vertice" << endl;
        cout << " 5. Eliminar arco" << endl;
        cout << " 6. Imprimir grafo" << endl;
        cout << " 7. BFS" << endl;
        cout << " 8. DFS" << endl;
        cout << " 9. Dijkstra" << endl;
        cout << "10. Cargar grafo de ejemplo (Monterrey) en la estructura activa" << endl;
        cout << "11. Reiniciar ambos grafos (vacios)" << endl;
        cout << " 0. Salir" << endl;
        op = leerEntero("Opcion: ");

        if (op == 1) {
            usaLista = !usaLista;
            cout << "Ahora usas " << (usaLista ? "la lista" : "la matriz") << " de adyacencia." << endl;
        } else if (op >= 2 && op <= 9) {
            if (usaLista) ejecutar(lista, op);
            else ejecutar(matriz, op);
        } else if (op == 10) {
            if (usaLista) lista = Graph<string>(verticesMty(), arcosMty());
            else matriz = GraphM<string>(verticesMty(), arcosMty());
            cout << "Grafo de ejemplo cargado." << endl;
        } else if (op == 11) {
            lista = Graph<string>();
            matriz = GraphM<string>();
            cout << "Grafos reiniciados." << endl;
        } else if (op != 0) {
            cout << "Opcion invalida." << endl;
        }
    }
    cout << "Adios" << endl;
    return 0;
}
