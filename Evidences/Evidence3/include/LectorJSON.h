#ifndef LectorJSON_h
#define LectorJSON_h
#include <fstream>
#include <string>
#include <vector>
#include "Registro.h"
#include "BST.h"

using namespace std;

// Lector propio del JSON, aprovechando que hay un objeto por linea:
// {"month": "Nov", "day": 13, "year": 2024, "time": "04:46:01", "ip": "10.14.14.131", "message": "SQL Injection Attempt"},

// registro que no paso la validacion
struct Invalido {
    int posicion;   // numero de registro dentro del arreglo (1, 2, 3, ...)
    int linea;      // linea del archivo
    string motivo;
};

// quita espacios al inicio y al final
inline string quitarEspacios(string s) {
    int inicio = 0;
    int fin = (int)s.size() - 1;
    while (inicio <= fin && (s[inicio] == ' ' || s[inicio] == '\t' || s[inicio] == '\r')) inicio++;
    while (fin >= inicio && (s[fin] == ' ' || s[fin] == '\t' || s[fin] == '\r')) fin--;
    return s.substr(inicio, fin - inicio + 1);
}

// busca "campo": valor dentro de la linea
// regresa 0 si no existe, 1 si el valor es texto, 2 si el valor es un numero entero
// y -1 si el valor viene mal escrito; deja el valor en 'valor'
inline int obtenerCampo(string linea, string campo, string& valor) {
    // buscamos la llave entre comillas
    int pos = (int)linea.find("\"" + campo + "\"");
    if (pos == (int)string::npos) {
        // el campo no existe
        return 0;
    }
    // nos movemos despues de la llave
    pos += (int)campo.size() + 2;
    // saltamos espacios
    while (pos < (int)linea.size() && linea[pos] == ' ') pos++;
    // debe venir ':'
    if (pos >= (int)linea.size() || linea[pos] != ':') {
        return -1;
    }
    pos++;
    // saltamos espacios
    while (pos < (int)linea.size() && linea[pos] == ' ') pos++;
    // validamos si el valor es texto
    if (pos < (int)linea.size() && linea[pos] == '"') {
        // leemos hasta la siguiente comilla
        int fin = (int)linea.find('"', pos + 1);
        if (fin == (int)string::npos) {
            // no se cerro la comilla
            return -1;
        }
        valor = linea.substr(pos + 1, fin - pos - 1);
        return 1;
    }
    // si no es texto, leemos el numero hasta ',' o '}'
    int fin = pos;
    while (fin < (int)linea.size() && linea[fin] != ',' && linea[fin] != '}') fin++;
    valor = quitarEspacios(linea.substr(pos, fin - pos));
    // validamos que sea un entero
    if (valor.empty() || valor.size() > 9) {
        return -1;
    }
    for (int i = 0; i < (int)valor.size(); i++) {
        if (valor[i] < '0' || valor[i] > '9') {
            return -1;
        }
    }
    return 2;
}

// convierte una linea en Registro
// regresa "" si es valido o el motivo si es invalido
inline string validarLinea(string linea, Registro& r) {
    // validamos que sea un objeto { ... }
    if (linea.empty() || linea[0] != '{' || linea[linea.size() - 1] != '}') {
        return "objeto JSON mal formado";
    }
    string campos[6] = {"month", "day", "year", "time", "ip", "message"};
    bool esTexto[6] = {true, false, false, true, true, true};
    string valores[6];
    // leemos los 6 campos
    string faltan = "";
    for (int i = 0; i < 6; i++) {
        int tipo = obtenerCampo(linea, campos[i], valores[i]);
        if (tipo == 0) {
            // el campo no existe, lo acumulamos para reportarlos todos
            faltan += (faltan == "" ? "" : ", ") + campos[i];
        } else if (tipo == -1) {
            return "valor mal escrito en '" + campos[i] + "'";
        } else if ((tipo == 1) != esTexto[i]) {
            return "tipo incorrecto en '" + campos[i] + "' (se esperaba " + (esTexto[i] ? "texto" : "numero") + ")";
        }
    }
    if (faltan != "") {
        return "falta el campo: " + faltan;
    }

    // validamos el mes
    int mes = numeroMes(valores[0]);
    if (mes == 0) {
        return "mes inexistente: \"" + valores[0] + "\"";
    }
    // validamos el año
    int year = stoi(valores[2]);
    if (year < 1970 || year > 2100) {
        return "anio fuera de rango: " + valores[2];
    }
    // validamos el dia segun el mes y el año
    int day = stoi(valores[1]);
    if (day < 1 || day > diasDelMes(mes, year)) {
        return "dia imposible: " + valores[0] + " " + valores[1] + " de " + valores[2] +
               " (ese mes tiene " + to_string(diasDelMes(mes, year)) + " dias)";
    }
    // validamos la hora
    int segundos;
    if (!validarHora(valores[3], segundos)) {
        return "hora invalida: \"" + valores[3] + "\"";
    }
    // validamos la IP
    unsigned int ipNum;
    if (!ipAEntero(valores[4], ipNum)) {
        return "IP mal formada: \"" + valores[4] + "\"";
    }
    // validamos que el mensaje no este vacio
    if (quitarEspacios(valores[5]) == "") {
        return "mensaje vacio";
    }

    // todo es valido, llenamos el registro
    r.month = valores[0];
    r.day = day;
    r.year = year;
    r.time = valores[3];
    r.ip = valores[4];
    r.message = valores[5];
    r.ipNum = ipNum;
    r.fecha = year * 10000 + mes * 100 + day;
    r.segundos = segundos;
    return "";
}

// lee el archivo, guarda los validos y los invalidos y construye el BST de IPs
// (una sola vez, al leer). Regresa los registros leidos o -1 si no se pudo abrir
inline int leerArchivo(string nombre, vector<Registro>& validos, vector<Invalido>& invalidos, BST<unsigned int>& arbol) {
    ifstream archivo(nombre);
    // validamos que el archivo se haya abierto
    if (!archivo.is_open()) {
        return -1;
    }
    string linea;
    int numLinea = 0;
    int leidos = 0;
    // leemos linea por linea
    while (getline(archivo, linea)) {
        numLinea++;
        linea = quitarEspacios(linea);
        // quitamos la coma del final
        if (!linea.empty() && linea[linea.size() - 1] == ',') {
            linea = quitarEspacios(linea.substr(0, linea.size() - 1));
        }
        // ignoramos lineas vacias y los corchetes del arreglo
        if (linea == "" || linea == "[" || linea == "]") {
            continue;
        }
        // es un registro
        leidos++;
        Registro r;
        string motivo = validarLinea(linea, r);
        if (motivo == "") {
            // es valido: lo guardamos y metemos su IP al BST
            validos.push_back(r);
            arbol.insert(r.ipNum);
        } else {
            // es invalido: guardamos la posicion y el motivo
            Invalido inv;
            inv.posicion = leidos;
            inv.linea = numLinea;
            inv.motivo = motivo;
            invalidos.push_back(inv);
        }
    }
    archivo.close();
    return leidos;
}

#endif /* LectorJSON_h */