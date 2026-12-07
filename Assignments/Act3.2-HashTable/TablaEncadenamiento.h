#ifndef TablaEncadenamiento_h
#define TablaEncadenamiento_h

#include <iostream>
#include <iomanip>
#include <vector>
#include <list>
#include <stdexcept>

using namespace std;

// tabla hash con encadenamiento: cada casilla tiene una lista ligada
template <typename T>
class TablaEncadenamiento {
private:
    typedef int (*FuncionHash)(T, int);

    vector< list<T> > tabla;
    int n;
    int colisiones; // inserciones que cayeron en una lista que ya tenía algo
    FuncionHash h;

    int casilla(T dato) const;
public:
    TablaEncadenamiento(int m, FuncionHash funcion);
    int insert(T dato);
    void remove(T dato);
    bool search(T dato, int& comparaciones) const;
    void rehash(int nuevoM);
    void print(ostream& out = cout) const;
    void stats(ostream& out = cout) const;

    // auxiliares (para el main y las estadísticas)
    int findPosition(T dato) const;
    int hashOf(T dato) const;
    int listSize(int i) const;
    int size() const;
    int capacity() const;
    int getColisiones() const;
    double factorCarga() const;
    int casillasVacias() const;
    int listaMasLarga() const;
    double promedioExito() const;
    double promedioFracaso() const;
};

template <typename T>
TablaEncadenamiento<T>::TablaEncadenamiento(int m, FuncionHash funcion) {
    if (m <= 0) {
        throw invalid_argument("El tamano de la tabla debe ser mayor a 0");
    }
    tabla = vector< list<T> >(m);
    n = 0;
    colisiones = 0;
    h = funcion;
}

template <typename T>
int TablaEncadenamiento<T>::casilla(T dato) const {
    return h(dato, capacity());
}

// agrega el dato al final de la lista de su casilla y regresa la casilla
// lanza excepción si ya existía
template <typename T>
int TablaEncadenamiento<T>::insert(T dato) {
    int i = casilla(dato);
    for (typename list<T>::const_iterator it = tabla[i].begin(); it != tabla[i].end(); ++it) {
        if (*it == dato) {
            throw invalid_argument("La matricula ya existe");
        }
    }
    if (!tabla[i].empty()) colisiones++;
    tabla[i].push_back(dato);
    n++;
    return i;
}

// quita el nodo de su lista
template <typename T>
void TablaEncadenamiento<T>::remove(T dato) {
    int i = casilla(dato);
    for (typename list<T>::iterator it = tabla[i].begin(); it != tabla[i].end(); ++it) {
        if (*it == dato) {
            tabla[i].erase(it);
            n--;
            return;
        }
    }
    throw invalid_argument("La matricula no existe");
}

// busca en la lista de su casilla; cuenta cada matrícula que compara
// lista vacía = 0 comparaciones
template <typename T>
bool TablaEncadenamiento<T>::search(T dato, int& comparaciones) const {
    comparaciones = 0;
    int i = casilla(dato);
    for (typename list<T>::const_iterator it = tabla[i].begin(); it != tabla[i].end(); ++it) {
        comparaciones++;
        if (*it == dato) return true;
    }
    return false;
}

// crea una tabla de tamaño nuevoM y reinserta recorriendo la original en orden
template <typename T>
void TablaEncadenamiento<T>::rehash(int nuevoM) {
    vector< list<T> > vieja = tabla;
    tabla = vector< list<T> >(nuevoM);
    n = 0;
    colisiones = 0;
    for (size_t i = 0; i < vieja.size(); i++) {
        for (typename list<T>::const_iterator it = vieja[i].begin(); it != vieja[i].end(); ++it) {
            insert(*it);
        }
    }
}

template <typename T>
void TablaEncadenamiento<T>::print(ostream& out) const {
    for (size_t i = 0; i < tabla.size(); i++) {
        out << "  [" << setw(2) << i << "]";
        if (tabla[i].empty()) out << " (vacia)";
        for (typename list<T>::const_iterator it = tabla[i].begin(); it != tabla[i].end(); ++it) {
            out << " -> " << *it;
        }
        out << endl;
    }
}

template <typename T>
void TablaEncadenamiento<T>::stats(ostream& out) const {
    out << fixed << setprecision(3);
    out << "  n = " << n << ", m = " << capacity() << ", alfa = n/m = " << factorCarga() << endl;
    out << "  Casillas vacias: " << casillasVacias() << endl;
    out << "  Colisiones: " << colisiones << endl;
    out << "  Lista mas larga: " << listaMasLarga() << endl;
    out << "  Promedio de busqueda con exito: " << promedioExito() << " comparaciones" << endl;
    out << "  Promedio de busqueda sin exito: " << promedioFracaso() << " comparaciones" << endl;
}

// regresa la casilla donde está el dato o -1 si no existe
template <typename T>
int TablaEncadenamiento<T>::findPosition(T dato) const {
    int comparaciones;
    if (search(dato, comparaciones)) return casilla(dato);
    return -1;
}

template <typename T>
int TablaEncadenamiento<T>::hashOf(T dato) const {
    return casilla(dato);
}

template <typename T>
int TablaEncadenamiento<T>::listSize(int i) const {
    return static_cast<int>(tabla[i].size());
}

template <typename T>
int TablaEncadenamiento<T>::size() const {
    return n;
}

template <typename T>
int TablaEncadenamiento<T>::capacity() const {
    return static_cast<int>(tabla.size());
}

template <typename T>
int TablaEncadenamiento<T>::getColisiones() const {
    return colisiones;
}

template <typename T>
double TablaEncadenamiento<T>::factorCarga() const {
    return static_cast<double>(n) / capacity();
}

template <typename T>
int TablaEncadenamiento<T>::casillasVacias() const {
    int c = 0;
    for (size_t i = 0; i < tabla.size(); i++) {
        if (tabla[i].empty()) c++;
    }
    return c;
}

template <typename T>
int TablaEncadenamiento<T>::listaMasLarga() const {
    int mayor = 0;
    for (size_t i = 0; i < tabla.size(); i++) {
        if (listSize(i) > mayor) mayor = listSize(i);
    }
    return mayor;
}

// promedio de comparaciones al buscar cada dato guardado
template <typename T>
double TablaEncadenamiento<T>::promedioExito() const {
    if (n == 0) return 0;
    int total = 0;
    for (size_t i = 0; i < tabla.size(); i++) {
        for (typename list<T>::const_iterator it = tabla[i].begin(); it != tabla[i].end(); ++it) {
            int comparaciones;
            search(*it, comparaciones);
            total += comparaciones;
        }
    }
    return static_cast<double>(total) / n;
}

// una búsqueda fallida que cae en la casilla i compara toda su lista;
// se promedia entre las m casillas
template <typename T>
double TablaEncadenamiento<T>::promedioFracaso() const {
    int total = 0;
    for (size_t i = 0; i < tabla.size(); i++) total += listSize(i);
    return static_cast<double>(total) / capacity();
}

#endif /* TablaEncadenamiento_h */
