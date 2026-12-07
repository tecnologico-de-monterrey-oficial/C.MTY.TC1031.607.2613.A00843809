#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
#include <stdexcept>
#include "Hash.h"
#include "TablaEncadenamiento.h"
#include "TablaSondeo.h"

using namespace std;


const int M_ESCENARIO = 31;
const string BAJA = "A01287161";
const string ALTA = "A00846007";

// lee una matrícula por línea; ignora líneas vacías y quita \r, espacios y comas
vector<string> leerMatriculas(string archivo) {
    vector<string> mats;
    ifstream in(archivo);
    string linea;
    while (getline(in, linea)) {
        string limpia;
        for (size_t i = 0; i < linea.size(); i++) {
            char c = linea[i];
            if (c != '\r' && c != ' ' && c != '\t' && c != ',') limpia += c;
        }
        if (!limpia.empty()) mats.push_back(limpia);
    }
    return mats;
}

// escribe el mismo texto en pantalla y en el archivo
void emitir(ostream& archivo, string texto) {
    cout << texto;
    archivo << texto;
}

string titulo(string t) {
    return "\n==================== " + t + " ====================\n";
}

// alta en encadenamiento, dejando en 'out' lo que pasó
void altaEncadenamiento(TablaEncadenamiento<string>& tabla, string mat, ostream& out) {
    try {
        int c = tabla.insert(mat);
        out << "  Alta " << mat << ": h = " << c << " -> casilla " << c;
        if (tabla.listSize(c) > 1) {
            out << " (colision: la lista ya tenia " << tabla.listSize(c) - 1 << ")";
        }
        out << endl;
    } catch (invalid_argument& e) {
        out << "  Alta " << mat << ": RECHAZADA -> " << e.what();
        int p = tabla.findPosition(mat);
        if (p != -1) out << " (casilla " << p << ")";
        out << endl;
    }
}

// alta en sondeo lineal, dejando en 'out' lo que pasó
void altaSondeo(TablaSondeo<string>& tabla, string mat, ostream& out) {
    int m = tabla.capacity();
    int inicio = tabla.hashOf(mat);
    try {
        int c = tabla.insert(mat);
        out << "  Alta " << mat << ": h = " << inicio << " -> casilla " << c;
        if (c != inicio) {
            // sin lápidas en el camino, los sondeos son la distancia + 1
            out << " (colision, " << (c - inicio + m) % m + 1 << " sondeos)";
        }
        out << endl;
    } catch (invalid_argument& e) {
        out << "  Alta " << mat << ": RECHAZADA -> " << e.what();
        int p = tabla.findPosition(mat);
        if (p != -1) {
            int sondeos;
            tabla.search(mat, sondeos);
            out << " (casilla " << p << ", " << sondeos << " sondeos)";
        }
        out << endl;
    }
}

// baja en cualquiera de las dos tablas
template <typename Tabla>
void baja(Tabla& tabla, string mat, string mensaje, ostream& out) {
    try {
        tabla.remove(mat);
        out << "  Baja " << mat << ": OK, " << mensaje << endl;
    } catch (invalid_argument& e) {
        out << "  Baja " << mat << ": " << e.what() << endl;
    }
}

// imprime la tabla y sus estadísticas
template <typename Tabla>
void tablaYEstadisticas(const Tabla& tabla, ostream& out) {
    out << "\nTabla:\n";
    tabla.print(out);
    out << "\nEstadisticas:\n";
    tabla.stats(out);
}

int main(int argc, char* argv[]) {
    string archivoCSV = (argc > 1) ? argv[1] : "Students.csv";
    vector<string> mats = leerMatriculas(archivoCSV);
    if (mats.empty()) {
        cerr << "No pude leer matriculas de " << archivoCSV << endl;
        return 1;
    }

    ofstream outE("encadenamiento.out");
    ofstream outS("sondeo.out");
    if (!outE || !outS) {
        cerr << "No pude crear los archivos .out" << endl;
        return 1;
    }

    TablaEncadenamiento<string> enc(M_ESCENARIO, hashModulo);
    TablaSondeo<string> son(M_ESCENARIO, hashModulo, true);

    // PASO 1: carga
    {
        ostringstream e, s;
        string t = titulo("PASO 1: carga de " + to_string(mats.size()) + " matriculas (m = " +
                          to_string(M_ESCENARIO) + ")");
        e << t;
        s << t;
        for (size_t i = 0; i < mats.size(); i++) {
            altaEncadenamiento(enc, mats[i], e);
            altaSondeo(son, mats[i], s);
        }
        tablaYEstadisticas(enc, e);
        tablaYEstadisticas(son, s);
        emitir(outE, "\n######## TABLA HASH CON ENCADENAMIENTO ########\n" + e.str());
        emitir(outS, "\n######## TABLA HASH CON SONDEO LINEAL ########\n" + s.str());
    }

    // PASO 2: baja
    {
        ostringstream e, s;
        e << titulo("PASO 2: baja de " + BAJA);
        s << titulo("PASO 2: baja de " + BAJA);
        baja(enc, BAJA, "se quito el nodo de su lista", e);
        baja(son, BAJA, "casilla marcada como BORRADA", s);
        tablaYEstadisticas(enc, e);
        tablaYEstadisticas(son, s);
        emitir(outE, e.str());
        emitir(outS, s.str());
    }

    // PASO 3: buscar al dado de baja
    {
        ostringstream e, s;
        e << titulo("PASO 3: buscar " + BAJA);
        s << titulo("PASO 3: buscar " + BAJA);

        int comparaciones, sondeos;
        bool okE = enc.search(BAJA, comparaciones);
        bool okS = son.search(BAJA, sondeos);
        e << "  Buscar " << BAJA << ": " << (okE ? "ENCONTRADA" : "NO ENCONTRADA")
          << ", " << comparaciones << " comparaciones (casilla " << enc.hashOf(BAJA) << ")" << endl;
        s << "  CON lapidas: buscar " << BAJA << ": " << (okS ? "ENCONTRADA" : "NO ENCONTRADA")
          << ", " << sondeos << " sondeos (empieza en casilla " << son.hashOf(BAJA) << ")" << endl;

        // modo sin lápidas: otra tabla igual, pero la baja deja la casilla VACIA
        TablaSondeo<string> sinLap(M_ESCENARIO, hashModulo, false);
        for (size_t i = 0; i < mats.size(); i++) sinLap.insert(mats[i]);
        sinLap.remove(BAJA);

        int sondeos2;
        bool ok2 = sinLap.search(BAJA, sondeos2);
        s << "  SIN lapidas: buscar " << BAJA << ": " << (ok2 ? "ENCONTRADA" : "NO ENCONTRADA")
          << ", " << sondeos2 << " sondeos" << endl;

        s << "\n  SIN lapidas: busqueda de los " << mats.size() - 1 << " alumnos que siguen inscritos" << endl;
        int fallan = 0, fallanConLapidas = 0;
        for (size_t i = 0; i < mats.size(); i++) {
            if (mats[i] == BAJA) continue;
            int a, b;
            if (!son.search(mats[i], a)) fallanConLapidas++;
            if (!sinLap.search(mats[i], b)) {
                fallan++;
                s << "    FALLA " << mats[i] << " (h = " << sinLap.hashOf(mats[i])
                  << "): se detuvo en la casilla vaciada despues de " << b << " sondeos" << endl;
            }
        }
        s << "  Fallan SIN lapidas: " << fallan << " de " << mats.size() - 1 << endl;
        s << "  Fallan CON lapidas: " << fallanConLapidas << " de " << mats.size() - 1 << endl;
        s << "\n  Tabla en modo sin lapidas (despues de la baja):\n";
        sinLap.print(s);

        emitir(outE, e.str());
        emitir(outS, s.str());
    }

    // PASO 4: alta de alguien que ya está
    {
        ostringstream e, s;
        e << titulo("PASO 4: alta de " + ALTA);
        s << titulo("PASO 4: alta de " + ALTA);

        // antes de insertar: qué haría un insert "ingenuo" (pregunta 3)
        s << "  Simulacion (pregunta 3): insertar que usa la primera lapida sin seguir buscando" << endl;
        int ing = son.simularInsercionIngenua(ALTA);
        if (ing == -1) {
            s << "    " << ALTA << ": la encuentra antes de llegar a una lapida/VACIA -> no se duplica" << endl;
        } else {
            s << "    " << ALTA << ": la guardaria en la casilla " << ing << " -> QUEDARIA DUPLICADA" << endl;
        }
        s << "    Alumnos inscritos que SI quedarian duplicados con el insertar ingenuo:" << endl;
        int duplicados = 0;
        for (size_t i = 0; i < mats.size(); i++) {
            if (mats[i] == BAJA) continue;
            int c = son.simularInsercionIngenua(mats[i]);
            if (c != -1) {
                duplicados++;
                s << "      " << mats[i] << " (h = " << son.hashOf(mats[i])
                  << "): se guardaria otra vez en la lapida de la casilla " << c << endl;
            }
        }
        if (duplicados == 0) s << "      ninguno" << endl;
        s << endl;

        altaEncadenamiento(enc, ALTA, e);
        altaSondeo(son, ALTA, s);
        tablaYEstadisticas(enc, e);
        tablaYEstadisticas(son, s);
        emitir(outE, e.str());
        emitir(outS, s.str());
    }

    // PARTE 4
    // sin bajas; las tablas de m = 37 salen de rehash(37) sobre las de m = 31
    {
        ofstream outC("comparacion.out");
        ostringstream c;
        c << titulo("PARTE 4: h(k) vs polinomial (sin bajas, n = " + to_string(mats.size()) + ")");
        c << left << setw(12) << "Funcion" << setw(5) << "m" << setw(16) << "Tabla"
          << setw(8) << "alfa" << setw(8) << "Vacias" << setw(11) << "Colisiones"
          << setw(10) << "Max l/b" << setw(11) << "Prom exito" << "Prom fracaso" << endl;
        c << string(91, '-') << endl;

        int (*funciones[2])(string, int) = {hashModulo, hashPolinomial};
        string nombres[2] = {"h(k) mod m", "polinomial"};

        for (int f = 0; f < 2; f++) {
            TablaEncadenamiento<string> te(31, funciones[f]);
            TablaSondeo<string> ts(31, funciones[f]);
            for (size_t i = 0; i < mats.size(); i++) {
                te.insert(mats[i]);
                ts.insert(mats[i]);
            }
            for (int vuelta = 0; vuelta < 2; vuelta++) {
                if (vuelta == 1) {
                    te.rehash(37);
                    ts.rehash(37);
                }
                c << fixed << setprecision(3);
                c << left << setw(12) << nombres[f] << setw(5) << te.capacity() << setw(16) << "encadenamiento"
                  << setw(8) << te.factorCarga() << setw(8) << te.casillasVacias()
                  << setw(11) << te.getColisiones() << setw(10) << te.listaMasLarga()
                  << setw(11) << te.promedioExito() << te.promedioFracaso() << endl;
                c << left << setw(12) << nombres[f] << setw(5) << ts.capacity() << setw(16) << "sondeo lineal"
                  << setw(8) << ts.factorCarga() << setw(8) << ts.casillasVacias()
                  << setw(11) << ts.getColisiones() << setw(10) << ts.bloqueMasLargo()
                  << setw(11) << ts.promedioExito() << ts.promedioFracaso() << endl;
            }
        }

        // cómo reparte la polinomial con m = 31 (para explicar el resultado)
        c << "\nCasillas que usa la polinomial con m = 31:";
        vector<int> cuenta(31, 0);
        for (size_t i = 0; i < mats.size(); i++) cuenta[hashPolinomial(mats[i], 31)]++;
        int distintas = 0;
        for (int i = 0; i < 31; i++) {
            if (cuenta[i] > 0) {
                c << " " << i << "(" << cuenta[i] << ")";
                distintas++;
            }
        }
        c << "\nCasillas distintas: " << distintas << " de 31" << endl;
        c << "Ultimo digito -> casilla (polinomial, m = 31):";
        for (char d = '0'; d <= '9'; d++) c << " " << d << "->" << static_cast<int>(d) % 31;
        c << endl;

        emitir(outC, c.str());
    }

    return 0;
}
