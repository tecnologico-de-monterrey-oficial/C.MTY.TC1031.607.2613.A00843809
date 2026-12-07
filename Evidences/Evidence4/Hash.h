#ifndef Hash_h
#define Hash_h

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <stdexcept>

using namespace std;

// lo que guardo de cada ciudad: su nombre (la llave) y su número de vértice en el grafo
struct Ciudad {
    string nombre;
    int id;
};

// h(k) de la consigna, adaptada: suma de los códigos ASCII de la llave, mod m.
// la consigna la pide sobre el "código de ciudad"; el CSV no trae código, así que uso el nombre.
// uso unsigned char para que las letras con acento (bytes > 127 en UTF-8) no sumen negativo.
inline int hashSumaAscii(const string& llave, int m) {
    long long suma = 0;
    for (size_t i = 0; i < llave.size(); i++) {
        suma += static_cast<unsigned char>(llave[i]);
    }
    return static_cast<int>(suma % m);
}

inline bool esPrimo(int x) {
    if (x < 2) return false;
    for (int d = 2; d * d <= x; d++) {
        if (x % d == 0) return false;
    }
    return true;
}

inline int siguientePrimo(int x) {
    while (!esPrimo(x)) x++;
    return x;
}

// tabla hash con direccionamiento abierto y sondeo lineal: h, h+1, h+2... (mod m)
// basada en mi TablaSondeo de clase, pero guarda llave + valor (Ciudad) y puede crecer sola.
// no implemento borrar porque en esta evidencia nunca se borra una ciudad (así no hacen falta lápidas).
class TablaHash {
private:
    vector<Ciudad> tabla;
    vector<bool> ocupada;
    int n;
    int colisiones; // inserciones que no quedaron en su casilla h(k)
    bool crecer;    // true: rehash cuando alfa pasaría de 0.5
    int rehashes;

    void rehash(int nuevoM);
public:
    TablaHash(int m, bool crecerSola = true);
    bool insert(const string& nombre, int id); // false si ya existía
    bool search(const string& nombre, Ciudad& encontrada, int& sondeos) const;
    int getId(const string& nombre) const; // -1 si no existe

    int size() const { return n; }
    int capacity() const { return static_cast<int>(tabla.size()); }
    int getColisiones() const { return colisiones; }
    int getRehashes() const { return rehashes; }
    double factorCarga() const { return static_cast<double>(n) / capacity(); }
    int bloqueMasLargo() const;
    double promedioExito() const;
    void stats(ostream& out = cout) const;
};

inline TablaHash::TablaHash(int m, bool crecerSola) {
    if (m <= 0) {
        throw invalid_argument("El tamano de la tabla debe ser mayor a 0");
    }
    tabla = vector<Ciudad>(m);
    ocupada = vector<bool>(m, false);
    n = 0;
    colisiones = 0;
    crecer = crecerSola;
    rehashes = 0;
}

// crea una tabla más grande y vuelve a meter todo (las posiciones cambian porque cambia m)
inline void TablaHash::rehash(int nuevoM) {
    vector<Ciudad> viejaTabla = tabla;
    vector<bool> viejaOcupada = ocupada;
    tabla = vector<Ciudad>(nuevoM);
    ocupada = vector<bool>(nuevoM, false);
    n = 0;
    colisiones = 0;
    for (size_t i = 0; i < viejaTabla.size(); i++) {
        if (viejaOcupada[i]) insert(viejaTabla[i].nombre, viejaTabla[i].id);
    }
    rehashes++;
}

// avanza desde h(k) hasta encontrar la llave (ya existe) o una casilla vacía (ahí la pongo)
inline bool TablaHash::insert(const string& nombre, int id) {
    if (getId(nombre) != -1) return false;
    // si al meterla alfa pasaría de 0.5, primero crezco
    if (crecer && 2 * (n + 1) > capacity()) {
        rehash(siguientePrimo(2 * capacity()));
    }
    if (n == capacity()) {
        throw out_of_range("La tabla esta llena (m = " + to_string(capacity()) + ")");
    }
    int m = capacity();
    int inicio = hashSumaAscii(nombre, m);
    for (int k = 0; k < m; k++) {
        int i = (inicio + k) % m;
        if (!ocupada[i]) {
            tabla[i] = {nombre, id};
            ocupada[i] = true;
            if (i != inicio) colisiones++;
            n++;
            return true;
        }
    }
    return false; // no llega aquí porque ya revisé que no estuviera llena
}

// sondeos = casillas que revisé, contando la vacía donde me detengo si no está
inline bool TablaHash::search(const string& nombre, Ciudad& encontrada, int& sondeos) const {
    int m = capacity();
    int inicio = hashSumaAscii(nombre, m);
    sondeos = 0;
    for (int k = 0; k < m; k++) {
        int i = (inicio + k) % m;
        sondeos++;
        if (!ocupada[i]) return false;
        if (tabla[i].nombre == nombre) {
            encontrada = tabla[i];
            return true;
        }
    }
    return false;
}

inline int TablaHash::getId(const string& nombre) const {
    Ciudad c;
    int sondeos;
    if (search(nombre, c, sondeos)) return c.id;
    return -1;
}

// el bloque (cluster) más largo de casillas ocupadas seguidas, de forma circular
inline int TablaHash::bloqueMasLargo() const {
    int m = capacity();
    if (n == m) return m;
    int mayor = 0;
    for (int i = 0; i < m; i++) {
        int anterior = (i - 1 + m) % m;
        if (ocupada[i] && !ocupada[anterior]) {
            int largo = 0;
            int j = i;
            while (ocupada[j]) {
                largo++;
                j = (j + 1) % m;
            }
            if (largo > mayor) mayor = largo;
        }
    }
    return mayor;
}

// promedio de sondeos al buscar cada ciudad guardada
inline double TablaHash::promedioExito() const {
    if (n == 0) return 0;
    int total = 0;
    for (size_t i = 0; i < tabla.size(); i++) {
        if (ocupada[i]) {
            Ciudad c;
            int sondeos;
            search(tabla[i].nombre, c, sondeos);
            total += sondeos;
        }
    }
    return static_cast<double>(total) / n;
}

inline void TablaHash::stats(ostream& out) const {
    out << fixed << setprecision(3);
    out << "  n = " << n << ", m = " << capacity() << ", alfa = " << factorCarga()
        << ", rehashes = " << rehashes << endl;
    out << "  Colisiones: " << colisiones << ", bloque mas largo: " << bloqueMasLargo() << endl;
    out << "  Promedio de sondeos (busqueda exitosa): " << promedioExito() << endl;
}

#endif /* Hash_h */
