#ifndef TablaSondeo_h
#define TablaSondeo_h

#include <iostream>
#include <iomanip>
#include <vector>
#include <stdexcept>
#include "Casilla.h"

using namespace std;

// tabla hash con direccionamiento abierto y sondeo lineal: h, h+1, h+2... (mod m)
template <typename T>
class TablaSondeo {
private:
    typedef int (*FuncionHash)(T, int);

    vector< Casilla<T> > tabla;
    int n;
    int colisiones;   // inserciones que no quedaron en su casilla h(k)
    bool usarLapidas; // true: la baja deja BORRADA; false: la deja VACIA
    FuncionHash h;

    int casilla(T dato) const;
public:
    TablaSondeo(int m, FuncionHash funcion, bool lapidas = true);
    int insert(T dato);
    void remove(T dato);
    bool search(T dato, int& sondeos) const;
    void rehash(int nuevoM);
    void print(ostream& out = cout) const;
    void stats(ostream& out = cout) const;

    // auxiliares (para el main, la pregunta 3 y las estadísticas)
    int findPosition(T dato) const;
    int hashOf(T dato) const;
    int simularInsercionIngenua(T dato) const;
    int size() const;
    int capacity() const;
    int getColisiones() const;
    double factorCarga() const;
    int casillasVacias() const;
    int casillasBorradas() const;
    int bloqueMasLargo() const;
    double promedioExito() const;
    double promedioFracaso() const;
};

template <typename T>
TablaSondeo<T>::TablaSondeo(int m, FuncionHash funcion, bool lapidas) {
    if (m <= 0) {
        throw invalid_argument("El tamano de la tabla debe ser mayor a 0");
    }
    tabla = vector< Casilla<T> >(m);
    n = 0;
    colisiones = 0;
    usarLapidas = lapidas;
    h = funcion;
}

template <typename T>
int TablaSondeo<T>::casilla(T dato) const {
    return h(dato, capacity());
}

// avanza desde h(k): se acuerda de la primera BORRADA que vea, pero sigue
// hasta una VACIA para confirmar que no está repetida. Lo guarda en la
// primera BORRADA (si hubo) o en la VACIA, y regresa la casilla.
template <typename T>
int TablaSondeo<T>::insert(T dato) {
    int m = capacity();
    int inicio = casilla(dato);
    int primeraBorrada = -1;
    int destino = -1;
    for (int k = 0; k < m; k++) {
        int i = (inicio + k) % m;
        if (tabla[i].estado == VACIA) {
            destino = (primeraBorrada != -1) ? primeraBorrada : i;
            break;
        }
        if (tabla[i].estado == BORRADA) {
            if (primeraBorrada == -1) primeraBorrada = i;
        } else if (tabla[i].dato == dato) {
            throw invalid_argument("La matricula ya existe");
        }
    }
    // si di la vuelta completa sin ver VACIA, solo queda la lápida (si hubo)
    if (destino == -1) destino = primeraBorrada;
    if (destino == -1) {
        throw invalid_argument("La tabla esta llena");
    }
    if (destino != inicio) colisiones++;
    tabla[destino] = Casilla<T>(dato);
    n++;
    return destino;
}

// con lápidas marca la casilla como BORRADA; sin lápidas la deja VACIA
template <typename T>
void TablaSondeo<T>::remove(T dato) {
    int i = findPosition(dato);
    if (i == -1) {
        throw invalid_argument("La matricula no existe");
    }
    tabla[i] = Casilla<T>();
    if (usarLapidas) tabla[i].estado = BORRADA;
    n--;
}

// sondeos = casillas visitadas, contando la VACIA donde se detiene.
// las BORRADAS no detienen la búsqueda
template <typename T>
bool TablaSondeo<T>::search(T dato, int& sondeos) const {
    int m = capacity();
    int inicio = casilla(dato);
    sondeos = 0;
    for (int k = 0; k < m; k++) {
        int i = (inicio + k) % m;
        sondeos++;
        if (tabla[i].estado == VACIA) return false;
        if (tabla[i].estado == OCUPADA && tabla[i].dato == dato) return true;
    }
    return false;
}

// crea una tabla de tamaño nuevoM y reinserta recorriendo la original en orden
// (casilla 0, 1, 2...); las lápidas no se copian y las colisiones vuelven a 0
template <typename T>
void TablaSondeo<T>::rehash(int nuevoM) {
    vector< Casilla<T> > vieja = tabla;
    tabla = vector< Casilla<T> >(nuevoM);
    n = 0;
    colisiones = 0;
    for (size_t i = 0; i < vieja.size(); i++) {
        if (vieja[i].estado == OCUPADA) insert(vieja[i].dato);
    }
}

template <typename T>
void TablaSondeo<T>::print(ostream& out) const {
    int m = capacity();
    for (int i = 0; i < m; i++) {
        out << "  [" << setw(2) << i << "] ";
        if (tabla[i].estado == VACIA) {
            out << "VACIA";
        } else if (tabla[i].estado == BORRADA) {
            out << "BORRADA (lapida)";
        } else {
            int casa = casilla(tabla[i].dato);
            out << tabla[i].dato << "  h=" << casa;
            if (casa != i) out << "  (desplazada " << (i - casa + m) % m << ")";
        }
        out << endl;
    }
}

template <typename T>
void TablaSondeo<T>::stats(ostream& out) const {
    out << fixed << setprecision(3);
    out << "  n = " << n << ", m = " << capacity() << ", alfa = n/m = " << factorCarga() << endl;
    out << "  Casillas vacias: " << casillasVacias() << " (borradas: " << casillasBorradas() << ")" << endl;
    out << "  Colisiones: " << colisiones << endl;
    out << "  Bloque mas largo: " << bloqueMasLargo() << endl;
    out << "  Promedio de busqueda con exito: " << promedioExito() << " sondeos" << endl;
    out << "  Promedio de busqueda sin exito: " << promedioFracaso() << " sondeos" << endl;
}

// regresa la casilla donde está el dato o -1 si no existe
template <typename T>
int TablaSondeo<T>::findPosition(T dato) const {
    int m = capacity();
    int inicio = casilla(dato);
    for (int k = 0; k < m; k++) {
        int i = (inicio + k) % m;
        if (tabla[i].estado == VACIA) return -1;
        if (tabla[i].estado == OCUPADA && tabla[i].dato == dato) return i;
    }
    return -1;
}

template <typename T>
int TablaSondeo<T>::hashOf(T dato) const {
    return casilla(dato);
}

// solo para la pregunta 3: dónde guardaría el dato un insert "ingenuo" que
// usa la primera lápida (o VACIA) sin seguir buscando. no modifica la tabla.
// regresa -1 si encuentra el dato antes (no se duplicaría) o si está llena
template <typename T>
int TablaSondeo<T>::simularInsercionIngenua(T dato) const {
    int m = capacity();
    int inicio = casilla(dato);
    for (int k = 0; k < m; k++) {
        int i = (inicio + k) % m;
        if (tabla[i].estado != OCUPADA) return i;
        if (tabla[i].dato == dato) return -1;
    }
    return -1;
}

template <typename T>
int TablaSondeo<T>::size() const {
    return n;
}

template <typename T>
int TablaSondeo<T>::capacity() const {
    return static_cast<int>(tabla.size());
}

template <typename T>
int TablaSondeo<T>::getColisiones() const {
    return colisiones;
}

template <typename T>
double TablaSondeo<T>::factorCarga() const {
    return static_cast<double>(n) / capacity();
}

template <typename T>
int TablaSondeo<T>::casillasVacias() const {
    int c = 0;
    for (size_t i = 0; i < tabla.size(); i++) {
        if (tabla[i].estado == VACIA) c++;
    }
    return c;
}

template <typename T>
int TablaSondeo<T>::casillasBorradas() const {
    int c = 0;
    for (size_t i = 0; i < tabla.size(); i++) {
        if (tabla[i].estado == BORRADA) c++;
    }
    return c;
}

// bloque más largo de casillas seguidas que no están vacías (OCUPADA o
// BORRADA, porque las dos obligan a seguir sondeando). es circular.
template <typename T>
int TablaSondeo<T>::bloqueMasLargo() const {
    int m = capacity();
    if (casillasVacias() == 0) return m;
    int mayor = 0;
    for (int i = 0; i < m; i++) {
        int anterior = (i - 1 + m) % m;
        // empieza un bloque si i no está vacía y la anterior sí
        if (tabla[i].estado != VACIA && tabla[anterior].estado == VACIA) {
            int largo = 0;
            int j = i;
            while (tabla[j].estado != VACIA) {
                largo++;
                j = (j + 1) % m;
            }
            if (largo > mayor) mayor = largo;
        }
    }
    return mayor;
}

// promedio de sondeos al buscar cada dato guardado
template <typename T>
double TablaSondeo<T>::promedioExito() const {
    if (n == 0) return 0;
    int total = 0;
    for (size_t i = 0; i < tabla.size(); i++) {
        if (tabla[i].estado == OCUPADA) {
            int sondeos;
            search(tabla[i].dato, sondeos);
            total += sondeos;
        }
    }
    return static_cast<double>(total) / n;
}

// una búsqueda fallida que empieza en la casilla i avanza hasta la primera
template <typename T>
double TablaSondeo<T>::promedioFracaso() const {
    int m = capacity();
    int total = 0;
    for (int i = 0; i < m; i++) {
        int sondeos = 0;
        for (int k = 0; k < m; k++) {
            sondeos++;
            if (tabla[(i + k) % m].estado == VACIA) break;
        }
        total += sondeos;
    }
    return static_cast<double>(total) / m;
}

#endif /* TablaSondeo_h */
