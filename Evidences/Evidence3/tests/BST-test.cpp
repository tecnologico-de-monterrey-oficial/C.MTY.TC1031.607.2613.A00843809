#include <iostream>
#include <string>
#include <vector>
using namespace std;

#include "../include/BST.h"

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

int main() {

    // demo de clase
    BST<int> bst;
    bst.insert(40);
    bst.insert(20);
    bst.insert(10);
    bst.insert(60);

    bst.print();
    bst.visit("preOrder");
    bst.visit("inOrder");
    bst.visit("postOrder");
    bst.remove(40);
    bst.print();

    cout << "\n===== PRUEBAS BST =====\n";
    int comps;

    // arbol vacio
    BST<unsigned int> vacio;
    int c = vacio.search(5, comps);
    revisar("Busqueda en BST vacio: contador, comparaciones, size, height", "0 0 0 0",
            to_string(c) + " " + to_string(comps) + " " + to_string(vacio.size()) + " " + to_string(vacio.height()));

    // repetidos incrementan el contador
    BST<unsigned int> arbol;
    vector<unsigned int> llaves = {50, 30, 70, 20, 40, 60, 80, 30, 30, 80};
    for (int i = 0; i < (int)llaves.size(); i++) arbol.insert(llaves[i]);
    revisar("Repetidos no crean nodos (10 inserciones, 7 distintas)", "7", to_string(arbol.size()));
    revisar("Contador de 30 (insertado 3 veces)", "3", to_string(arbol.search(30, comps)));
    revisar("Comparaciones para buscar 30 (50 -> 30)", "2", to_string(comps));
    revisar("Buscar llave inexistente 65: contador", "0", to_string(arbol.search(65, comps)));
    revisar("Buscar 65 recorre solo una rama (50 -> 70 -> 60)", "3", to_string(comps));
    revisar("Altura del arbol balanceado de 7 nodos", "3", to_string(arbol.height()));

    // inorden con contadores
    vector<unsigned int> datos;
    vector<int> conteos;
    arbol.inOrder(datos, conteos);
    string inorden = "";
    for (int i = 0; i < (int)datos.size(); i++) {
        inorden += (i > 0 ? " " : "") + to_string(datos[i]) + "x" + to_string(conteos[i]);
    }
    revisar("Inorden ordenado con contadores", "20x1 30x3 40x1 50x1 60x1 70x1 80x2", inorden);

    // remove: raiz con dos hijos y hoja
    arbol.remove(50);
    arbol.remove(20);
    arbol.inOrder(datos, conteos);
    inorden = "";
    for (int i = 0; i < (int)datos.size(); i++) {
        inorden += (i > 0 ? " " : "") + to_string(datos[i]) + "x" + to_string(conteos[i]);
    }
    revisar("remove(50) raiz con dos hijos y remove(20) hoja", "30x3 40x1 60x1 70x1 80x2 size=5",
            inorden + " size=" + to_string(arbol.size()));

    // insertar llaves YA ORDENADAS degenera el BST en una lista
    BST<unsigned int> degenerado;
    for (unsigned int i = 1; i <= 1000; i++) degenerado.insert(i);
    degenerado.search(1000, comps);
    revisar("1000 llaves ordenadas: altura = n (lista ligada)", "1000", to_string(degenerado.height()));
    revisar("Buscar la ultima en el arbol degenerado", "1000", to_string(comps));

    cout << "\nResultado: " << pruebasOk << " de " << pruebasTotal << " pruebas correctas.\n";

    return 0;
}