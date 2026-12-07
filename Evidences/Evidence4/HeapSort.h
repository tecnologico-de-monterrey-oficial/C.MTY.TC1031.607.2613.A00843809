#ifndef HeapSort_h
#define HeapSort_h
#include <vector>
#include "Heap.h"
#include "MinHeap.h"

using namespace std;

// Heap Sort ascendente (de menor a mayor):
// 1) meto todo en un MinHeap (construcción en O(n))
// 2) saco el tope una y otra vez: siempre sale el menor que queda
template <typename T>
vector<T> heapSortAscendente(vector<T> lista) {
    MinHeap<T> minHeap(lista);
    vector<T> resultado;
    while (!minHeap.empty()) {
        resultado.push_back(minHeap.pop());
    }
    return resultado;
}

// Heap Sort descendente (de mayor a menor):
// igual, pero con un MaxHeap: siempre sale el mayor que queda
template <typename T>
vector<T> heapSortDescendente(vector<T> lista) {
    Heap<T> maxHeap(lista);
    vector<T> resultado;
    while (!maxHeap.empty()) {
        resultado.push_back(maxHeap.pop());
    }
    return resultado;
}

#endif /* HeapSort_h */
