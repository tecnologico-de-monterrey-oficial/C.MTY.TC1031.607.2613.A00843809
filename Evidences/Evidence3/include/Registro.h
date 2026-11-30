#ifndef Registro_h
#define Registro_h
#include <string>

using namespace std;

struct Registro {
    // campos del archivo
    string month;       // "Jan" ... "Dec"
    int day;
    int year;
    string time;        // "HH:MM:SS"
    string ip;          // IPv4 en texto
    string message;

    // campos derivados para comparar rapido
    unsigned int ipNum; // IP como entero de 32 bits
    int fecha;          // aaaammdd, por ejemplo 20241113
    int segundos;       // hora en segundos desde 00:00:00

    // linea con el formato de los archivos de salida
    // Nov 13 2024 04:46:01 10.14.14.131 SQL Injection Attempt
    string toString() const {
        return month + " " + to_string(day) + " " + to_string(year) + " " + time + " " + ip + " " + message;
    }
};

// Orden obligatorio: IP (numerica) -> fecha -> hora -> mensaje (alfabetico)
// regresa negativo si a va antes, 0 si son iguales, positivo si a va despues
inline int compararRegistros(const Registro& a, const Registro& b) {
    // comparamos la IP como numero
    if (a.ipNum != b.ipNum) {
        return (a.ipNum < b.ipNum) ? -1 : 1;
    }
    // si la IP es igual, comparamos la fecha
    if (a.fecha != b.fecha) {
        return (a.fecha < b.fecha) ? -1 : 1;
    }
    // si la fecha es igual, comparamos la hora
    if (a.segundos != b.segundos) {
        return (a.segundos < b.segundos) ? -1 : 1;
    }
    // si todo empata, comparamos el mensaje en orden alfabetico
    return a.message.compare(b.message);
}

// operadores para poder usar Mayor<Registro> y Menor<Registro> en el Heap
inline bool operator<(const Registro& a, const Registro& b) {
    return compararRegistros(a, b) < 0;
}
inline bool operator>(const Registro& a, const Registro& b) {
    return compararRegistros(a, b) > 0;
}

// regresa el numero de mes (1..12) o 0 si no existe
inline int numeroMes(string mes) {
    string meses[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    for (int i = 0; i < 12; i++) {
        if (meses[i] == mes) {
            return i + 1;
        }
    }
    return 0;
}

inline bool esBisiesto(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

inline int diasDelMes(int mes, int year) {
    int dias[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    // febrero tiene 29 dias en año bisiesto
    if (mes == 2 && esBisiesto(year)) {
        return 29;
    }
    return dias[mes - 1];
}

// valida "HH:MM:SS" y calcula los segundos
inline bool validarHora(string t, int& segundos) {
    // validamos el formato: 8 caracteres con ':' en las posiciones 2 y 5
    if (t.size() != 8 || t[2] != ':' || t[5] != ':') {
        return false;
    }
    // validamos que lo demas sean digitos
    for (int i = 0; i < 8; i++) {
        if (i == 2 || i == 5) continue;
        if (t[i] < '0' || t[i] > '9') {
            return false;
        }
    }
    int hh = (t[0] - '0') * 10 + (t[1] - '0');
    int mm = (t[3] - '0') * 10 + (t[4] - '0');
    int ss = (t[6] - '0') * 10 + (t[7] - '0');
    // validamos los rangos
    if (hh > 23 || mm > 59 || ss > 59) {
        return false;
    }
    segundos = hh * 3600 + mm * 60 + ss;
    return true;
}

// valida una IPv4 "a.b.c.d" (4 octetos de 0 a 255) y la convierte a entero:
// a*2^24 + b*2^16 + c*2^8 + d
// asi 10.14.9.200 < 10.14.100.3 como numero (como texto seria al reves)
inline bool ipAEntero(string s, unsigned int& resultado) {
    unsigned int total = 0;
    int octetos = 0;
    int i = 0;
    int n = (int)s.size();
    // leemos los 4 octetos
    while (octetos < 4) {
        // el octeto debe empezar con un digito
        if (i >= n || s[i] < '0' || s[i] > '9') {
            return false;
        }
        int valor = 0;
        int digitos = 0;
        // leemos los digitos del octeto
        while (i < n && s[i] >= '0' && s[i] <= '9') {
            valor = valor * 10 + (s[i] - '0');
            digitos++;
            if (digitos > 3) {
                return false;
            }
            i++;
        }
        // validamos el rango del octeto
        if (valor > 255) {
            return false;
        }
        // agregamos el octeto al numero
        total = total * 256 + valor;
        octetos++;
        // despues de los primeros 3 octetos debe venir un punto
        if (octetos < 4) {
            if (i >= n || s[i] != '.') {
                return false;
            }
            i++;
        }
    }
    // no debe sobrar texto
    if (i != n) {
        return false;
    }
    resultado = total;
    return true;
}

// convierte el entero de 32 bits de vuelta a texto "a.b.c.d"
inline string enteroAIp(unsigned int x) {
    return to_string((x >> 24) & 255) + "." + to_string((x >> 16) & 255) + "." +
           to_string((x >> 8) & 255) + "." + to_string(x & 255);
}

#endif /* Registro_h */