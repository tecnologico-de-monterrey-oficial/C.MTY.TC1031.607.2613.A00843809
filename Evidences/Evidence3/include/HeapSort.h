#ifndef HeapSort_h
#define HeapSort_h
#include <vector>
#include "Heap.h"

using namespace std;

// Heap Sort usando nuestro Heap
// 1) insertamos todos los elementos en el heap  -> n * O(log n)
// 2) sacamos la raiz uno por uno                -> n * O(log n)
// Total: O(n log n) en todos los casos
// Con Mayor<T> queda de mayor a menor, con Menor<T> de menor a mayor
// Regresa por referencia las comparaciones y la altura del heap lleno
template <typename T, typename Compare>
void heapSort(vector<T>& list, long long& comparisons, int& height) {
    // creamos el heap vacio
    Heap<T, Compare> heap;
    // insertamos todos los elementos
    for (int i = 0; i < (int)list.size(); i++) {
        heap.push(list[i]);
    }
    // guardamos la altura con todos los elementos
    height = heap.height();
    // sacamos la raiz uno por uno y la guardamos en la lista
    for (int i = 0; i < (int)list.size(); i++) {
        list[i] = heap.top();
        heap.pop();
    }
    // guardamos las comparaciones que hizo el heap
    comparisons = heap.getComparisons();
}

#endif /* HeapSort_h */
