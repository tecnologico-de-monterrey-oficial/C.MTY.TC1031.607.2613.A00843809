#ifndef MinHeap_h
#define MinHeap_h
#include <vector>
#include <iostream>
#include <stdexcept>

using namespace std;

// Min Heap: el dato con MAYOR prioridad es el MÁS PEQUEÑO y siempre está en la raíz.
// Es igual que Heap, pero cambiando los '>' por '<' al comparar.
template <typename T>
class MinHeap {
private:
    vector<T> heap;
    void swap(int a, int b);
    void siftUp(int index);
    void siftDown(int index);
public:
    MinHeap() {}
    MinHeap(vector<T> list);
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
MinHeap<T>::MinHeap(vector<T> list) {
    heap = list;
    int lastParent = static_cast<int>(heap.size()) / 2 - 1;
    for (int parent = lastParent; parent >= 0; parent--) {
        siftDown(parent);
    }
}

template <typename T>
void MinHeap<T>::swap(int a, int b) {
    T temp = heap[a];
    heap[a] = heap[b];
    heap[b] = temp;
}

// sift-up: sube el elemento mientras sea MENOR que su padre
template <typename T>
void MinHeap<T>::siftUp(int index) {
    while (index > 0) {
        int father = (index - 1) / 2;
        if (heap[index] < heap[father]) {
            swap(index, father);
            index = father;
        } else {
            return;
        }
    }
}

// sift-down: baja el elemento mientras algún hijo sea MENOR que él
template <typename T>
void MinHeap<T>::siftDown(int index) {
    int n = static_cast<int>(heap.size());
    while (true) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        // asumo que el menor es el propio elemento
        int smallest = index;
        if (left < n && heap[left] < heap[smallest]) {
            smallest = left;
        }
        if (right < n && heap[right] < heap[smallest]) {
            smallest = right;
        }
        if (smallest == index) {
            return;
        }
        swap(index, smallest);
        index = smallest;
    }
}

// push: agrega al final y sube con sift-up
template <typename T>
void MinHeap<T>::push(T data) {
    heap.push_back(data);
    siftUp(static_cast<int>(heap.size()) - 1);
}

// pop: saca y regresa el menor (requiere al menos 1 dato)
template <typename T>
T MinHeap<T>::pop() {
    if (heap.empty()) {
        throw out_of_range("pop: el heap esta vacio");
    }
    T result = heap[0];
    heap[0] = heap.back();
    heap.pop_back();
    if (!heap.empty()) {
        siftDown(0);
    }
    return result;
}

// top: regresa el menor sin quitarlo (requiere al menos 1 dato)
template <typename T>
T MinHeap<T>::top() const {
    if (heap.empty()) {
        throw out_of_range("top: el heap esta vacio");
    }
    return heap[0];
}

template <typename T>
bool MinHeap<T>::empty() const {
    return heap.empty();
}

template <typename T>
int MinHeap<T>::size() const {
    return static_cast<int>(heap.size());
}

template <typename T>
void MinHeap<T>::print() const {
    for (int i = 0; i < size(); i++) {
        cout << heap[i] << " ";
    }
    cout << endl;
}

template <typename T>
void MinHeap<T>::printTree(int index, int space) const {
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

#endif /* MinHeap_h */
