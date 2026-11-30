#include <iostream>
#include <string>
#include <vector>
using namespace std;
#include "../include/Heap.h"
#include "../include/HeapSort.h"

int pruebasOk = 0;
int pruebasTotal = 0;

// imprime el resultado esperado vs el obtenido
void revisar(string nombre, string esperado, string obtenido) {
    pruebasTotal++;
    if (esperado == obtenido) {
        pruebasOk++;
        cout << "[OK]    ";
    } else {
        cout << "[FALLA] ";
    }
    cout << nombre << "\n        esperado: " << esperado << "\n        obtenido: " << obtenido << "\n";
}

string vecToStr(vector<int> v) {
    string s = "[";
    for (int i = 0; i < (int)v.size(); i++) {
        s += (i > 0 ? " " : "") + to_string(v[i]);
    }
    return s + "]";
}

// saca todos los elementos del heap en orden
template <typename Compare>
string vaciar(Heap<int, Compare>& heap) {
    vector<int> salida;
    while (!heap.empty()) {
        salida.push_back(heap.top());
        heap.pop();
    }
    return vecToStr(salida);
}

int main() {

    // demo de clase
    Heap<int, Mayor<int>> heap;
    heap.push(10);
    heap.push(20);
    heap.push(5);
    heap.push(30);
    heap.push(15);
    heap.push(25);
    heap.print();
    heap.printTree(0, 0);

    cout << "\n===== PRUEBAS HEAP =====\n";

    // heap vacio
    Heap<int, Mayor<int>> vacio;
    revisar("Heap vacio: empty / size / height", "1 0 0",
            to_string(vacio.empty()) + " " + to_string(vacio.size()) + " " + to_string(vacio.height()));

    // top y pop en heap vacio lanzan excepcion en lugar de tronar
    string r1 = "sin excepcion";
    string r2 = "sin excepcion";
    try { vacio.top(); } catch (out_of_range& e) { r1 = "excepcion"; }
    try { vacio.pop(); } catch (out_of_range& e) { r2 = "excepcion"; }
    revisar("top() y pop() en heap vacio", "excepcion excepcion", r1 + " " + r2);

    // un solo elemento
    Heap<int, Mayor<int>> uno;
    uno.push(42);
    string r3 = to_string(uno.top()) + " " + to_string(uno.height());
    uno.pop();
    r3 += " " + to_string(uno.empty());
    revisar("Un elemento: top, height, empty despues de pop", "42 1 1", r3);

    // MaxHeap y MinHeap con la misma clase, solo cambia el comparador
    vector<int> datos = {5, 3, 17, 10, 84, 19, 6, 22, 9};
    Heap<int, Mayor<int>> maxHeap;
    Heap<int, Menor<int>> minHeap;
    for (int i = 0; i < (int)datos.size(); i++) {
        maxHeap.push(datos[i]);
        minHeap.push(datos[i]);
    }
    revisar("MaxHeap extrae de mayor a menor", "[84 22 19 17 10 9 6 5 3]", vaciar(maxHeap));
    revisar("MinHeap extrae de menor a mayor", "[3 5 6 9 10 17 19 22 84]", vaciar(minHeap));

    // constructor en base a una lista (heapify)
    Heap<int, Mayor<int>> desdeLista(datos);
    revisar("Constructor con lista (heapify)", "[84 22 19 17 10 9 6 5 3]", vaciar(desdeLista));

    // valores repetidos
    Heap<int, Mayor<int>> repetidos;
    vector<int> rep = {7, 7, 7, 1, 7};
    for (int i = 0; i < (int)rep.size(); i++) repetidos.push(rep[i]);
    revisar("Valores repetidos", "[7 7 7 7 1]", vaciar(repetidos));

    // altura = floor(log2 n) + 1
    vector<int> ns = {1, 2, 3, 4, 7, 8, 15, 1024};
    string alturas = "";
    for (int k = 0; k < (int)ns.size(); k++) {
        Heap<int, Mayor<int>> h;
        for (int i = 0; i < ns[k]; i++) h.push(i);
        alturas += (k > 0 ? " " : "") + to_string(h.height());
    }
    revisar("height() para n = 1,2,3,4,7,8,15,1024", "1 2 2 3 3 4 4 11", alturas);

    // sift-down elige al hijo correcto: al quitar 100 el nuevo top es 90 (no 80)
    Heap<int, Mayor<int>> sd;
    vector<int> s = {100, 80, 90, 10, 20, 30};
    for (int i = 0; i < (int)s.size(); i++) sd.push(s[i]);
    sd.pop();
    revisar("Sift-down elige al hijo con mas prioridad", "90", to_string(sd.top()));

    // contador de comparaciones: insertar 1..7 en un MaxHeap obliga a subir hasta la raiz
    // i=2:1, i=3:1, i=4:2, i=5:2, i=6:2, i=7:2 -> 10 comparaciones
    Heap<int, Mayor<int>> cont;
    for (int i = 1; i <= 7; i++) cont.push(i);
    revisar("Comparaciones de sift-up (peor caso, 7 elementos)", "10", to_string(cont.getComparisons()));

    cout << "\n===== PRUEBAS HEAP SORT =====\n";
    long long comps;
    int alt;

    vector<int> v0;
    heapSort<int, Mayor<int>>(v0, comps, alt);
    revisar("Vector vacio", "[] comps=0 altura=0", vecToStr(v0) + " comps=" + to_string(comps) + " altura=" + to_string(alt));

    vector<int> v1 = {5};
    heapSort<int, Menor<int>>(v1, comps, alt);
    revisar("Un elemento", "[5] comps=0", vecToStr(v1) + " comps=" + to_string(comps));

    vector<int> asc = {9, -3, 0, 15, 2, 2, -8, 100};
    vector<int> desc = asc;
    heapSort<int, Menor<int>>(asc, comps, alt);
    revisar("MinHeap -> ascendente (negativos y repetidos)", "[-8 -3 0 2 2 9 15 100]", vecToStr(asc));
    heapSort<int, Mayor<int>>(desc, comps, alt);
    revisar("MaxHeap -> descendente", "[100 15 9 2 2 0 -3 -8]", vecToStr(desc));

    vector<int> ordenado = {1, 2, 3, 4, 5, 6};
    heapSort<int, Menor<int>>(ordenado, comps, alt);
    revisar("Entrada ya ordenada", "[1 2 3 4 5 6]", vecToStr(ordenado));

    vector<int> iguales = {4, 4, 4, 4};
    heapSort<int, Mayor<int>>(iguales, comps, alt);
    revisar("Todos iguales", "[4 4 4 4]", vecToStr(iguales));

    cout << "\nResultado: " << pruebasOk << " de " << pruebasTotal << " pruebas correctas.\n";

    return 0;
}