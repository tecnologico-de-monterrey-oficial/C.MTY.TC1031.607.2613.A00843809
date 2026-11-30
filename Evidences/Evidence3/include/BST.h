#if !defined(BST_H)
#define BST_H

#include <iostream>
#include <string>
#include <vector>
#include "NodeT.h"

using namespace std;

// BST donde cada nodo guarda un contador de apariciones:
// si se inserta un dato repetido se incrementa el contador en lugar de crear un nodo
template <typename T>
class BST {
private:
    NodeT<T>* root;
    int numNodes;   // numero de nodos (datos distintos)
    void printTree(NodeT<T>* node, string prefix, bool isRight, bool isRoot);
    void preOrder(NodeT<T>* node);
    void inOrder(NodeT<T>* node);
    void postOrder(NodeT<T>* node);
    void inOrder(NodeT<T>* node, vector<T>& datos, vector<int>& conteos);
    int height(NodeT<T>* node);
    void clear(NodeT<T>* node);
public:
    BST() : root(nullptr), numNodes(0) {}
    ~BST();
    void insert(T data);
    bool find(T data);
    int search(T data, int& comparisons);
    int size();
    int height();
    void inOrder(vector<T>& datos, vector<int>& conteos);
    void print();
    void visit(string method);
    void remove(T data);
};

template <typename T>
BST<T>::~BST() {
    // liberamos todos los nodos
    clear(root);
}

template <typename T>
void BST<T>::clear(NodeT<T>* node) {
    if (node == nullptr) return;
    clear(node->left);
    clear(node->right);
    delete node;
}

template <typename T>
void BST<T>::insert(T data) {
    // Validamos si el árbol está vacío
    if (root == nullptr) {
        // el árbol está vacío
        // apuntamos root al nuevo nodo
        root = new NodeT<T>(data);
        numNodes++;
    } else {
        // el árbol no está vacío
        // creamos un apuntador aux igual a root
        NodeT<T>* aux = root;
        // creamos un apuntador father igual a root
        NodeT<T>* father = root;
        // itero en el árbol hasta encontrar donde voy a insertar el nodo
        while (aux != nullptr) {
            // valido si aux->data es igual a data
            if (aux->data == data) {
                // son iguales
                // incrementamos el contador en lugar de crear un nodo
                aux->count++;
                return;
            } else {
                // hacemos father igual a aux
                father = aux;
                // recorremos aux
                if (data < aux->data) {
                    aux = aux->left;
                } else {
                    aux = aux->right;
                }
            }
        }
        // inserto el nodo en el lado correspondiente
        if (data < father->data) {
            // el nodo va al lado izquierdo de father
            father->left = new NodeT<T>(data);
        } else {
            // el nodo va al lado derecho de father
            father->right = new NodeT<T>(data);
        }
        numNodes++;
    }
}

template <typename T>
bool BST<T>::find(T data) {
    // reutilizamos search: si el contador es mayor a 0 el dato existe
    int comparisons;
    return search(data, comparisons) > 0;
}

// regresa cuantas veces aparece data (0 si no esta)
// y en comparisons cuantos nodos se compararon
template <typename T>
int BST<T>::search(T data, int& comparisons) {
    // iniciamos el contador de comparaciones en 0
    comparisons = 0;
    // creamos un apuntador aux igual a root
    NodeT<T>* aux = root;
    // itero en el árbol hasta encontrar el nodo a buscar o llegar a nulo
    // solo bajamos por UNA rama, no recorremos todo el árbol
    while (aux != nullptr) {
        // contamos una comparacion por cada nodo visitado
        comparisons++;
        // valido si aux->data es igual a data
        if (aux->data == data) {
            // son iguales, regreso el contador
            return aux->count;
        } else {
            // recorremos aux
            if (data < aux->data) {
                aux = aux->left;
            } else {
                aux = aux->right;
            }
        }
    }
    // no se encontró el dato a buscar, regreso 0
    return 0;
}

template <typename T>
int BST<T>::size() {
    return numNodes;
}

// altura en niveles: árbol vacío = 0, solo root = 1
template <typename T>
int BST<T>::height(NodeT<T>* node) {
    if (node == nullptr) return 0;
    int leftHeight = height(node->left);
    int rightHeight = height(node->right);
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

template <typename T>
int BST<T>::height() {
    return height(root);
}

template <typename T>
void BST<T>::preOrder(NodeT<T>* node) {
    if (node == nullptr) return;
    cout << node->data << " ";
    preOrder(node->left);
    preOrder(node->right);
}

template <typename T>
void BST<T>::inOrder(NodeT<T>* node) {
    if (node == nullptr) return;
    inOrder(node->left);
    cout << node->data << " ";
    inOrder(node->right);
}

template <typename T>
void BST<T>::postOrder(NodeT<T>* node) {
    if (node == nullptr) return;
    postOrder(node->left);
    postOrder(node->right);
    cout << node->data << " ";
}

// inorden que guarda los datos (de menor a mayor) y sus contadores en vectores
template <typename T>
void BST<T>::inOrder(NodeT<T>* node, vector<T>& datos, vector<int>& conteos) {
    if (node == nullptr) return;
    inOrder(node->left, datos, conteos);
    datos.push_back(node->data);
    conteos.push_back(node->count);
    inOrder(node->right, datos, conteos);
}

template <typename T>
void BST<T>::inOrder(vector<T>& datos, vector<int>& conteos) {
    datos.clear();
    conteos.clear();
    inOrder(root, datos, conteos);
}

template <typename T>
void BST<T>::visit(string method) {
    if (method == "preOrder") {
        preOrder(root);
    }
    if (method == "inOrder") {
        inOrder(root);
    }
    if (method == "postOrder") {
        postOrder(root);
    }
    cout << endl;
}

template <typename T>
void BST<T>::remove(T data) {
    // creamos un apuntador aux igual a root y un father en nulo
    NodeT<T>* aux = root;
    NodeT<T>* father = nullptr;
    // buscamos el nodo a borrar
    while (aux != nullptr && !(aux->data == data)) {
        father = aux;
        if (data < aux->data) {
            aux = aux->left;
        } else {
            aux = aux->right;
        }
    }
    // validamos si no se encontró
    if (aux == nullptr) {
        // no existe, nos salimos de la función
        return;
    }
    // validamos si tiene dos hijos
    if (aux->left != nullptr && aux->right != nullptr) {
        // tiene dos hijos
        // buscamos el más grande del lado izquierdo
        NodeT<T>* fatherRemove = aux;
        NodeT<T>* auxRemove = aux->left;
        while (auxRemove->right != nullptr) {
            // recorremos los apuntadores hacia la derecha
            fatherRemove = auxRemove;
            auxRemove = auxRemove->right;
        }
        // copiamos el dato y el contador del más grande del lado izquierdo
        aux->data = auxRemove->data;
        aux->count = auxRemove->count;
        // conectamos el hijo izquierdo de auxRemove (si tiene) con su padre
        if (fatherRemove == aux) {
            fatherRemove->left = auxRemove->left;
        } else {
            fatherRemove->right = auxRemove->left;
        }
        // removemos auxRemove
        delete auxRemove;
    } else {
        // tiene uno o ningún hijo
        // tomamos el hijo que exista (o nulo si no tiene)
        NodeT<T>* child = (aux->left == nullptr) ? aux->right : aux->left;
        // validamos si el nodo a borrar es root
        if (father == nullptr) {
            root = child;
        } else if (father->left == aux) {
            father->left = child;
        } else {
            father->right = child;
        }
        // removemos aux
        delete aux;
    }
    numNodes--;
}



template <typename T>
void BST<T>::printTree(NodeT<T>* node, string prefix, bool isRight, bool isRoot) {
    if (node == nullptr) return;
    printTree(node->right, prefix + (isRoot ? "" : (isRight ? "      " : "|     ")), true, false);
    cout << prefix << (isRoot ? "" : (isRight ? ".---- " : "`---- ")) << node->data << "(" << node->count << ")" << endl;
    printTree(node->left,  prefix + (isRoot ? "" : (isRight ? "|     " : "      ")), false, false);
}

template <typename T>
void BST<T>::print() {
    if (root == nullptr) {
        cout << "(arbol vacio)" << endl;
        return;
    }
    printTree(root, "", false, true);
}


#endif // BST_H