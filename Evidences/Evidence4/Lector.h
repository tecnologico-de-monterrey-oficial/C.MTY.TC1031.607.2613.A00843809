#ifndef Lector_h
#define Lector_h

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>

using namespace std;

// una fila válida del CSV: una conexión dirigida de origen a destino
struct Conexion {
    string origen;
    string destino;
    int trenMin; // tiempo en tren, en minutos
    int trenKm;  // distancia en tren
    int autoMin; // tiempo en auto, en minutos
    int autoKm;  // distancia en auto
};

// una fila que no pasó la validación
struct FilaInvalida {
    int linea;     // número de línea en el archivo (el encabezado es la 1)
    string texto;  // la fila tal como venía
    string razon;
};

struct ResultadoLectura {
    int filasLeidas = 0; // filas de datos (sin encabezado)
    vector<Conexion> validas;
    vector<FilaInvalida> invalidas;
};

// quita espacios al inicio y al final (y el \r de archivos de Windows)
inline string recortar(const string& s) {
    size_t ini = 0;
    size_t fin = s.size();
    while (ini < fin && (s[ini] == ' ' || s[ini] == '\t' || s[ini] == '\r')) ini++;
    while (fin > ini && (s[fin - 1] == ' ' || s[fin - 1] == '\t' || s[fin - 1] == '\r')) fin--;
    return s.substr(ini, fin - ini);
}

// parte la línea por comas (el CSV no trae comillas)
inline vector<string> separar(const string& linea) {
    vector<string> campos;
    string actual;
    for (size_t i = 0; i < linea.size(); i++) {
        if (linea[i] == ',') {
            campos.push_back(recortar(actual));
            actual = "";
        } else {
            actual += linea[i];
        }
    }
    campos.push_back(recortar(actual));
    return campos;
}

// "H:MM" -> minutos. regresa -1 si el formato es inválido (ej. "1:75")
inline int aMinutos(const string& t) {
    size_t p = t.find(':');
    if (p == string::npos || p == 0 || p + 3 != t.size()) return -1;
    int horas = 0;
    for (size_t i = 0; i < p; i++) {
        if (t[i] < '0' || t[i] > '9') return -1;
        horas = horas * 10 + (t[i] - '0');
    }
    if (t[p + 1] < '0' || t[p + 1] > '9' || t[p + 2] < '0' || t[p + 2] > '9') return -1;
    int minutos = (t[p + 1] - '0') * 10 + (t[p + 2] - '0');
    if (minutos > 59) return -1;
    return horas * 60 + minutos;
}

// texto -> entero. 'ok' queda en false si no es un número entero (acepta signo -)
inline int aEntero(const string& s, bool& ok) {
    ok = false;
    if (s.empty()) return 0;
    size_t i = 0;
    bool negativo = false;
    if (s[0] == '-') {
        negativo = true;
        i = 1;
        if (s.size() == 1) return 0;
    }
    int valor = 0;
    for (; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') return 0;
        valor = valor * 10 + (s[i] - '0');
    }
    ok = true;
    return negativo ? -valor : valor;
}

// valida una línea ya separada. si es válida llena 'c' y regresa "";
// si no, regresa la razón. NO revisa duplicados (eso lo hace quien llama)
inline string validarFila(const vector<string>& campos, Conexion& c) {
    if (campos.size() != 6) {
        return "tiene " + to_string(campos.size()) + " campos (se esperan 6)";
    }
    for (size_t i = 0; i < campos.size(); i++) {
        if (campos[i].empty()) return "campo vacio (columna " + to_string(i + 1) + ")";
    }
    if (campos[0] == campos[1]) return "origen y destino son la misma ciudad";
    c.origen = campos[0];
    c.destino = campos[1];
    c.trenMin = aMinutos(campos[2]);
    if (c.trenMin < 0) return "tiempo de tren invalido (" + campos[2] + ")";
    c.autoMin = aMinutos(campos[4]);
    if (c.autoMin < 0) return "tiempo de auto invalido (" + campos[4] + ")";
    bool ok1, ok2;
    c.trenKm = aEntero(campos[3], ok1);
    c.autoKm = aEntero(campos[5], ok2);
    if (!ok1 || !ok2) return "distancia no numerica";
    if (c.trenKm <= 0 || c.autoKm <= 0) return "distancia debe ser mayor a 0";
    if (c.trenMin <= 0 || c.autoMin <= 0) return "tiempo debe ser mayor a 0";
    return "";
}

// lee todas las líneas del flujo. la primera es el encabezado.
// duplicado = misma pareja (origen, destino); se conserva la primera.
inline ResultadoLectura leerConexiones(istream& in) {
    ResultadoLectura r;
    string linea;
    int numLinea = 0;
    while (getline(in, linea)) {
        numLinea++;
        if (numLinea == 1) continue; // encabezado
        if (recortar(linea).empty()) continue; // línea en blanco al final: no es fila
        r.filasLeidas++;
        Conexion c;
        string razon = validarFila(separar(linea), c);
        if (razon.empty()) {
            // reviso si ya tenía esa pareja (son ~200 filas, una búsqueda lineal alcanza)
            for (size_t i = 0; i < r.validas.size(); i++) {
                if (r.validas[i].origen == c.origen && r.validas[i].destino == c.destino) {
                    razon = "conexion duplicada (se conserva la primera)";
                    break;
                }
            }
        }
        if (razon.empty()) {
            r.validas.push_back(c);
        } else {
            r.invalidas.push_back({numLinea, recortar(linea), razon});
        }
    }
    return r;
}

inline ResultadoLectura leerArchivo(const string& ruta) {
    ifstream archivo(ruta);
    if (!archivo.is_open()) {
        throw runtime_error("No se pudo abrir el archivo " + ruta);
    }
    return leerConexiones(archivo);
}

#endif /* Lector_h */
