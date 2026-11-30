#ifndef Heap_h
#define Heap_h
#include <vector>
#include <iostream>
#include <stdexcept>

using namespace std;

// Comparadores para el heap
// compare(a, b) regresa true si a tiene MAS prioridad que b (a va mas arriba)
// MaxHeap: el mayor queda en la raiz
template <typename T>
struct Mayor {
    bool operator()(const T& a, const T& b) const { return a > b; }
};
// MinHeap: el menor queda en la raiz
template <typename T>
struct Menor {
    bool operator()(const T& a, const T& b) const { return a < b; }
};

template <typename T, typename Compare>
class Heap {
private:
    vector<T> heap;
    Compare compare;
    long long comparisons;  // contador de comparaciones
    void swap(int a, int b);
    bool priority(int a, int b);
    void siftUp(int index);
    void siftDown(int index);
public:
    Heap() : comparisons(0) {};
    Heap(vector<T> list);
    void push(T data);
    void pop();
    T top();
    int size();
    bool empty();
    int height();
    long long getComparisons();
    void resetComparisons();
    void print();
    void printTree(int index, int space);
};


// constructor en base a una lista (heapify)
template <typename T, typename Compare>
Heap<T, Compare>::Heap(vector<T> list) {
    // copiamos la lista al heap
    heap = list;
    comparisons = 0;
    // determinar cual es el ultimo de los padres
    int lastParent = (int)heap.size() / 2 - 1;
    // iteramos desde el ultimo de los padres hasta el primero
    int parent = lastParent;
    while (parent >= 0) {
        // bajamos al padre hasta su lugar
        siftDown(parent);
        parent--;
    }
}


// swap function to swap two elements in the heap
template <typename T, typename Compare>
void Heap<T, Compare>::swap(int a, int b) {
    T temp = heap[a];
    heap[a] = heap[b];
    heap[b] = temp;
}

// compara dos indices del heap y cuenta la comparacion
template <typename T, typename Compare>
bool Heap<T, Compare>::priority(int a, int b) {
    // incrementamos el contador de comparaciones
    comparisons++;
    // regresamos si heap[a] tiene mas prioridad que heap[b]
    return compare(heap[a], heap[b]);
}

// subir (sift-up): sube el elemento mientras tenga mas prioridad que su padre
template <typename T, typename Compare>
void Heap<T, Compare>::siftUp(int index) {
    // itero mientras el indice no sea la raiz
    while (index > 0) {
        // encuentro el indice del padre
        int father = (index - 1) / 2;
        // comparo si el indice tiene mas prioridad que el padre
        if (priority(index, father)) {
            // si tiene mas prioridad
            // intercambio los valores
            swap(index, father);
            // hago que el indice sea igual al padre
            index = father;
        } else {
            // no tiene mas prioridad
            // ya esta en su lugar, me salgo
            return;
        }
    }
}

// bajar (sift-down): baja el elemento mientras algun hijo tenga mas prioridad
template <typename T, typename Compare>
void Heap<T, Compare>::siftDown(int index) {
    int n = (int)heap.size();
    // itero mientras el indice tenga al menos un hijo
    while (index * 2 + 1 < n) {
        // calculo los indices de los hijos
        int left = index * 2 + 1;
        int right = index * 2 + 2;
        // supongo que el hijo con mas prioridad es el izquierdo
        int best = left;
        // valido si existe el hijo derecho y si tiene mas prioridad que el izquierdo
        if (right < n && priority(right, left)) {
            // el derecho es el mejor
            best = right;
        }
        // comparo si el mejor hijo tiene mas prioridad que el padre
        if (priority(best, index)) {
            // si tiene mas prioridad
            // intercambio los valores
            swap(index, best);
            // hago que el indice sea igual al mejor hijo
            index = best;
        } else {
            // el padre ya tiene mas prioridad que sus hijos
            // me salgo de la funcion
            return;
        }
    }
}

template <typename T, typename Compare>
void Heap<T, Compare>::push(T data) {
    // agrego el elemento al final de lista
    heap.push_back(data);
    // subo el elemento agregado hasta su lugar
    siftUp((int)heap.size() - 1);
}

template <typename T, typename Compare>
void Heap<T, Compare>::pop() {
    // validamos que el heap no este vacio
    if (heap.empty()) {
        throw out_of_range("pop() en un heap vacio");
    }
    // pasamos el ultimo elemento a la raiz
    heap[0] = heap[heap.size() - 1];
    // borramos el ultimo
    heap.pop_back();
    // si quedan elementos, bajamos la nueva raiz
    if (!heap.empty()) {
        siftDown(0);
    }
}

template <typename T, typename Compare>
T Heap<T, Compare>::top() {
    // validamos que el heap no este vacio
    if (heap.empty()) {
        throw out_of_range("top() en un heap vacio");
    }
    // la raiz es el elemento con mas prioridad
    return heap[0];
}

template <typename T, typename Compare>
int Heap<T, Compare>::size() {
    return (int)heap.size();
}

template <typename T, typename Compare>
bool Heap<T, Compare>::empty() {
    return heap.empty();
}

// altura en niveles: vacio = 0, un elemento = 1
// como el heap es un arbol completo, la altura es floor(log2 n) + 1
template <typename T, typename Compare>
int Heap<T, Compare>::height() {
    int n = (int)heap.size();
    int levels = 0;
    // cada nivel tiene el doble de nodos que el anterior
    while (n > 0) {
        levels++;
        n = n / 2;
    }
    return levels;
}

template <typename T, typename Compare>
long long Heap<T, Compare>::getComparisons() {
    return comparisons;
}

template <typename T, typename Compare>
void Heap<T, Compare>::resetComparisons() {
    comparisons = 0;
}

// print function to print the elements of the heap
template <typename T, typename Compare>
void Heap<T, Compare>::print() {
    for (int i = 0; i < (int)heap.size(); i++) {
        cout << heap[i] << " ";
    }
    cout << endl;
}

// print del tree
template <typename T, typename Compare>
void Heap<T, Compare>::printTree(int index, int space) {
    if (index >= (int)heap.size()) {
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