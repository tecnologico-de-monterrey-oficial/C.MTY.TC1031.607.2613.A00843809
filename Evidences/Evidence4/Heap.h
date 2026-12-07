#ifndef Heap_h
#define Heap_h
#include <vector>
#include <iostream>
#include <stdexcept>

using namespace std;


template <typename T>
class Heap {
private:
    vector<T> heap;
    void swap(int a, int b);
    void siftUp(int index);
    void siftDown(int index);
public:
    Heap() {}
    Heap(vector<T> list);
    void push(T data);
    T pop();
    T top() const;
    bool empty() const;
    int size() const;
    void print() const;
    void printTree(int index, int space) const;
};

// constructor en base a una lista (heapify)
template <typename T>
Heap<T>::Heap(vector<T> list) {
    // copio la lista tal cual
    heap = list;
    // determinar cual es el ultimo de los padres (los que están después son hojas)
    int lastParent = static_cast<int>(heap.size()) / 2 - 1;
    // voy desde el ultimo de los padres hasta la raiz haciendo sift-down
    for (int parent = lastParent; parent >= 0; parent--) {
        siftDown(parent);
    }
}

// swap function to swap two elements in the heap
template <typename T>
void Heap<T>::swap(int a, int b) {
    T temp = heap[a];
    heap[a] = heap[b];
    heap[b] = temp;
}

// sift-up: sube el elemento en 'index' mientras sea mayor que su padre
template <typename T>
void Heap<T>::siftUp(int index) {
    // si llego a la raíz (index 0) ya no hay padre y me detengo
    while (index > 0) {
        // encuentro el indice del padre
        int father = (index - 1) / 2;
        // comparo si el valor del indice es mayor al valor del padre
        if (heap[index] > heap[father]) {
            // si es mayor, intercambio los valores
            swap(index, father);
            // ahora el elemento está donde estaba el padre
            index = father;
        } else {
            // ya no es mayor, el heap quedó bien
            return;
        }
    }
}

// sift-down: baja el elemento en 'index' mientras algún hijo sea mayor que él
template <typename T>
void Heap<T>::siftDown(int index) {
    int n = static_cast<int>(heap.size());
    while (true) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        // asumo que el mayor es el propio elemento
        int largest = index;
        // si existe el hijo izquierdo y es mayor, él es el mayor
        if (left < n && heap[left] > heap[largest]) {
            largest = left;
        }
        // si existe el hijo derecho y es mayor que el mayor actual, él es el mayor
        if (right < n && heap[right] > heap[largest]) {
            largest = right;
        }
        // si ningún hijo es mayor, ya quedó en su lugar
        if (largest == index) {
            return;
        }
        // intercambio con el hijo mayor y sigo bajando
        swap(index, largest);
        index = largest;
    }
}

// push: agrega un dato y lo sube hasta su lugar (sift-up)
template <typename T>
void Heap<T>::push(T data) {
    // agrego el elemento al final de lista
    heap.push_back(data);
    // lo subo desde el índice del elemento agregado
    siftUp(static_cast<int>(heap.size()) - 1);
}

// pop: saca y regresa el dato con mayor prioridad (requiere al menos 1 dato)
template <typename T>
T Heap<T>::pop() {
    if (heap.empty()) {
        throw out_of_range("pop: el heap esta vacio");
    }
    // guardo la raíz, que es el resultado
    T result = heap[0];
    // el último elemento pasa a ser la raíz y quito el último
    heap[0] = heap.back();
    heap.pop_back();
    // si quedó algo, hundo la nueva raíz hasta su lugar
    if (!heap.empty()) {
        siftDown(0);
    }
    return result;
}

// top: regresa el dato con mayor prioridad sin quitarlo (requiere al menos 1 dato)
template <typename T>
T Heap<T>::top() const {
    if (heap.empty()) {
        throw out_of_range("top: el heap esta vacio");
    }
    return heap[0];
}

// empty: true si no hay datos
template <typename T>
bool Heap<T>::empty() const {
    return heap.empty();
}

// size: cantidad de datos
template <typename T>
int Heap<T>::size() const {
    return static_cast<int>(heap.size());
}

// print function to print the elements of the heap
template <typename T>
void Heap<T>::print() const {
    for (int i = 0; i < size(); i++) {
        cout << heap[i] << " ";
    }
    cout << endl;
}

// print del tree (el árbol se ve de lado: la raíz a la izquierda)
template <typename T>
void Heap<T>::printTree(int index, int space) const {
    if (index >= size()) {
        return;
    }
    space += 5;
    printTree(2 * index + 2, space);
    cout << endl;
    for (int i = 5; i < space; i++) {
        cout << " ";
    }
    cout << heap[index] << "\n";
    printTree(2 * index + 1, space);
}

#endif /* Heap_h */
