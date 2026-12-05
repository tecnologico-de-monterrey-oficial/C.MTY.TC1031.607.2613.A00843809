// Act 2.7 - Árbol Heap: Fila Priorizada
// Menú para probar Heap (MaxHeap) y MinHeap
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <limits>
#include <cstdlib>
#include "Heap.h"
#include "MinHeap.h"
#include "HeapSort.h"

using namespace std;

// lee un entero validando la entrada (si escriben letras, vuelve a pedir)
int leerEntero(const string& mensaje) {
    int valor;
    cout << mensaje;
    while (!(cin >> valor)) {
        if (cin.eof()) {
            cout << endl << "Fin de la entrada. Adios" << endl;
            exit(0);
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Entrada invalida, intenta de nuevo: ";
    }
    // tiro lo que sobre en la línea (el salto de línea)
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return valor;
}

void mostrarVector(const vector<int>& v) {
    for (size_t i = 0; i < v.size(); i++) {
        cout << v[i] << " ";
    }
    cout << endl;
}

// heapSort con una lista que escribe el usuario (o una de ejemplo)
void menuHeapSort() {
    cout << "Escribe los numeros separados por espacio y presiona Enter" << endl;
    cout << "(Enter sin nada usa la lista de ejemplo): ";
    string linea;
    getline(cin, linea);
    istringstream iss(linea);
    vector<int> lista;
    int x;
    while (iss >> x) {
        lista.push_back(x);
    }
    if (lista.empty()) {
        lista = {5, 3, 8, 1, 9, 2, 7, 3};
    }
    cout << "Lista original:   ";
    mostrarVector(lista);
    cout << "Heap Sort ascendente (MinHeap):   ";
    mostrarVector(heapSortAscendente(lista));
    cout << "Heap Sort descendente (MaxHeap):  ";
    mostrarVector(heapSortDescendente(lista));
}

// las operaciones son iguales para Heap y MinHeap, así que uso una plantilla
// H puede ser Heap<int> o MinHeap<int>
template <typename H>
void ejecutar(H& h, int op) {
    switch (op) {
        case 2: {
            int valor = leerEntero("Valor a insertar: ");
            h.push(valor);
            cout << "Insertado: " << valor << endl;
            break;
        }
        case 3:
            // pop requiere al menos 1 dato, por eso reviso antes
            if (h.empty()) {
                cout << "El heap esta vacio, no hay tope que eliminar." << endl;
            } else {
                cout << "Tope eliminado: " << h.pop() << endl;
            }
            break;
        case 4:
            if (h.empty()) {
                cout << "El heap esta vacio, no hay tope." << endl;
            } else {
                cout << "Tope: " << h.top() << endl;
            }
            break;
        case 5:
            cout << (h.empty() ? "Si, esta vacio." : "No, tiene datos.") << endl;
            break;
        case 6:
            cout << "Tamano: " << h.size() << endl;
            break;
        case 7:
            cout << "Arreglo: ";
            h.print();
            cout << "Arbol (de lado, raiz a la izquierda):" << endl;
            h.printTree(0, 0);
            break;
        default:
            break;
    }
}

int main() {
    Heap<int> maxHeap;
    MinHeap<int> minHeap;
    bool esMax = true;
    int op = -1;

    while (op != 0) {
        cout << "Heap activo: " << (esMax ? "MaxHeap" : "MinHeap")
             << " (tamano " << (esMax ? maxHeap.size() : minHeap.size()) << ")" << endl;
        cout << "1. Cambiar de heap (MaxHeap <-> MinHeap)" << endl;
        cout << "2. Insertar valor (push)" << endl;
        cout << "3. Eliminar tope (pop)" << endl;
        cout << "4. Consultar tope (top)" << endl;
        cout << "5. Esta vacio? (empty)" << endl;
        cout << "6. Tamano (size)" << endl;
        cout << "7. Mostrar heap" << endl;
        cout << "8. Heap Sort (ascendente y descendente)" << endl;
        cout << "0. Salir" << endl;
        op = leerEntero("Opcion: ");

        if (op == 1) {
            esMax = !esMax;
            cout << "Ahora usas el " << (esMax ? "MaxHeap" : "MinHeap") << endl;
        } else if (op >= 2 && op <= 7) {
            if (esMax) {
                ejecutar(maxHeap, op);
            } else {
                ejecutar(minHeap, op);
            }
        } else if (op == 8) {
            menuHeapSort();
        } else if (op != 0) {
            cout << "Opcion invalida." << endl;
        }
    }
    cout << "Adios" << endl;
    return 0;
}