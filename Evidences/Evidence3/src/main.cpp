// Evidencia 3 - Heaps (MaxHeap / MinHeap), Heap Sort y BST
// Juan Angel Narvaez Torres
// Compilar (desde la raiz): g++ -std=c++17 -Wall -O2 -Iinclude src/main.cpp -o evidencia3
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <cmath>
#include <iomanip>
using namespace std;

#include "../include/Registro.h"
#include "../include/Heap.h"
#include "../include/HeapSort.h"
#include "../include/BST.h"
#include "../include/LectorJSON.h"

// nombres de los archivos (rutas desde la carpeta raiz del proyecto)
const string ARCHIVO_ENTRADA = "data/log607-3.json";
string SALIDA_1 = "outputs/output607-1.out";
string SALIDA_2 = "outputs/output607-2.out";

// par (IP, numero de registros) para el top 10
struct IpConteo {
    unsigned int ip;
    int registros;
};

// comparador del MaxHeap del top 10:
// primero el que tenga mas registros; si empatan, primero la IP menor
struct MasRegistros {
    bool operator()(const IpConteo& a, const IpConteo& b) const {
        if (a.registros != b.registros) {
            return a.registros > b.registros;
        }
        return a.ip < b.ip;
    }
};

// textos de las predicciones
string predicciones[5] = {"", "aproximadamente igual", "aproximadamente el doble",
                          "un poco mas del doble", "aproximadamente cuatro veces"};

bool finEntrada = false;   // el usuario cerro la entrada

// pide un numero entre minimo y maximo hasta que sea valido
// regresa -1 si se termino la entrada
int leerOpcion(string mensaje, int minimo, int maximo) {
    while (true) {
        cout << mensaje;
        string linea;
        // validamos que se pueda leer
        if (!getline(cin, linea)) {
            finEntrada = true;
            return -1;
        }
        linea = quitarEspacios(linea);
        // validamos que sean solo digitos
        bool esNumero = (linea != "" && linea.size() <= 9);
        for (int i = 0; i < (int)linea.size(); i++) {
            if (linea[i] < '0' || linea[i] > '9') {
                esNumero = false;
            }
        }
        if (!esNumero) {
            cout << "  Entrada invalida: escribe un numero entre " << minimo << " y " << maximo << ".\n";
            continue;
        }
        // validamos el rango
        int valor = stoi(linea);
        if (valor < minimo || valor > maximo) {
            cout << "  Opcion fuera de rango: debe ser entre " << minimo << " y " << maximo << ".\n";
            continue;
        }
        return valor;
    }
}

// ceil(log2 n) con enteros
int techoLog2(int n) {
    int k = 0;
    long long potencia = 1;
    while (potencia < n) {
        potencia *= 2;
        k++;
    }
    return k;
}

// clasifica cuanto crecieron las comparaciones al duplicar los datos
// en la opcion teorica mas cercana: 1 (igual), 2 (doble), 2*log(2n)/log(n) (n log n), 4 (n^2)
int clasificarCrecimiento(double razon, int n) {
    double esperado[5] = {0, 1.0, 2.0, 2.0 * log2(2.0 * n) / log2((double)n), 4.0};
    int mejor = 1;
    for (int i = 2; i <= 4; i++) {
        if (fabs(razon - esperado[i]) < fabs(razon - esperado[mejor])) {
            mejor = i;
        }
    }
    return mejor;
}

// opciones 1 y 2: ordenar con MaxHeap (Mayor) o MinHeap (Menor)
template <typename Compare>
void ordenar(vector<Registro>& validos, string tipoHeap, string archivoSalida) {
    if (validos.size() < 2) {
        cout << "Se necesitan al menos 2 registros validos para ordenar.\n";
        return;
    }
    // pedimos la prediccion
    cout << "\nPrediccion: si el archivo tuviera el DOBLE de registros,\n"
         << "como creceria el numero de comparaciones?\n";
    for (int i = 1; i <= 4; i++) {
        cout << "  " << i << ") " << predicciones[i] << "\n";
    }
    int prediccion = leerOpcion("Tu prediccion (1-4): ", 1, 4);
    if (prediccion == -1) return;

    // copiamos los registros para no alterar el vector original
    vector<Registro> datos = validos;
    long long comparaciones;
    int altura;
    // ordenamos y medimos el tiempo
    auto inicio = chrono::steady_clock::now();
    heapSort<Registro, Compare>(datos, comparaciones, altura);
    auto fin = chrono::steady_clock::now();
    double ms = chrono::duration<double, milli>(fin - inicio).count();

    // escribimos el archivo de salida
    ofstream salida(archivoSalida);
    if (!salida.is_open()) {
        cout << "No se pudo crear " << archivoSalida << "\n";
        return;
    }
    for (int i = 0; i < (int)datos.size(); i++) {
        salida << datos[i].toString() << "\n";
    }
    salida.close();

    // experimento: ordenamos el DOBLE de registros (los validos dos veces)
    // para medir de verdad cuanto crecen las comparaciones
    vector<Registro> doble = validos;
    for (int i = 0; i < (int)validos.size(); i++) {
        doble.push_back(validos[i]);
    }
    long long compsDoble;
    int alturaDoble;
    heapSort<Registro, Compare>(doble, compsDoble, alturaDoble);
    double razon = (double)compsDoble / comparaciones;
    int real = clasificarCrecimiento(razon, (int)validos.size());

    // mostramos los resultados
    cout << fixed << setprecision(3);
    cout << "\n Resultado (" << tipoHeap << ") \n";
    cout << "Archivo generado:       " << archivoSalida << "\n";
    cout << "Registros ordenados:    " << datos.size() << "\n";
    cout << "Tiempo de ejecucion:    " << ms << " ms\n";
    cout << "Comparaciones:          " << comparaciones << "\n";
    cout << "Altura del heap:        " << altura << " niveles (floor(log2 n) + 1)\n";
    cout << "Con el doble (" << doble.size() << " registros): " << compsDoble
         << " comparaciones -> crecio " << setprecision(2) << razon << " veces\n";
    cout << "Eso es: " << predicciones[real] << " (Heap Sort es O(n log n))\n";
    cout << "Tu prediccion: " << predicciones[prediccion] << " -> "
         << (prediccion == real ? "COINCIDIO" : "NO coincidio") << "\n";
    cout.unsetf(ios::fixed);
    cout << setprecision(6);
}

// opcion 3: top 10 de IPs con mas registros
void top10(BST<unsigned int>& arbol) {
    if (arbol.size() == 0) {
        cout << "No hay IPs registradas.\n";
        return;
    }
    // recorremos el BST en inorden para obtener cada IP con su conteo
    vector<unsigned int> ips;
    vector<int> conteos;
    arbol.inOrder(ips, conteos);
    // metemos cada par (IP, registros) en el MaxHeap
    Heap<IpConteo, MasRegistros> heap;
    for (int i = 0; i < (int)ips.size(); i++) {
        IpConteo par;
        par.ip = ips[i];
        par.registros = conteos[i];
        heap.push(par);
    }
    // sacamos los primeros 10
    cout << "\n TOP 10 IPs CON MAS REGISTROS\n";
    cout << left << setw(7) << "Lugar" << setw(18) << "IP" << "Registros\n";
    int lugar = 0;
    int ultimoConteo = 0;
    while (lugar < 10 && !heap.empty()) {
        IpConteo actual = heap.top();
        heap.pop();
        lugar++;
        ultimoConteo = actual.registros;
        cout << left << setw(7) << lugar << setw(18) << enteroAIp(actual.ip) << actual.registros << "\n";
    }
    cout << right;
    // revisamos si hay empate justo en el lugar 10
    int empatadas = 0;
    while (lugar == 10 && !heap.empty() && heap.top().registros == ultimoConteo) {
        empatadas++;
        heap.pop();
    }
    if (empatadas > 0) {
        cout << "Hay " << empatadas << (empatadas == 1 ? " IP mas" : " IPs mas") << " con "
             << ultimoConteo << " registros fuera del top 10 (desempate por IP menor).\n";
    }
    if (lugar < 10) {
        cout << "(Solo hay " << lugar << " IPs distintas)\n";
    }
}

// opcion 4: busqueda por IP con el BST
void buscar(BST<unsigned int>& arbol) {
    string ip;
    unsigned int ipNum;
    // pedimos la IP hasta que tenga formato valido
    while (true) {
        cout << "IP a buscar (ej. 10.14.9.200): ";
        if (!getline(cin, ip)) {
            finEntrada = true;
            return;
        }
        ip = quitarEspacios(ip);
        if (ipAEntero(ip, ipNum)) {
            break;
        }
        cout << "  IP mal escrita: deben ser 4 numeros de 0 a 255 separados por puntos.\n";
    }
    // buscamos en el BST
    int comparaciones;
    int veces = arbol.search(ipNum, comparaciones);
    int n = arbol.size();

    cout << "\n Busqueda en el BST \n";
    if (veces > 0) {
        cout << "La IP " << enteroAIp(ipNum) << " aparece " << veces << (veces == 1 ? " vez" : " veces") << " en el archivo.\n";
    } else {
        cout << "No hay registros para la IP " << enteroAIp(ipNum) << ".\n";
    }
    cout << "Comparaciones de la busqueda: " << comparaciones << "\n";
    cout << "Altura actual del BST:        " << arbol.height() << " niveles\n";
    if (n > 0) {
        cout << "IPs distintas (n):            " << n << "\n";
        cout << "ceil(log2 n):                 " << techoLog2(n) << "  (altura minima posible con n nodos)\n";
        cout << fixed << setprecision(2) << "La altura real es " << (double)arbol.height() / techoLog2(n) << " veces la minima.\n";
        cout.unsetf(ios::fixed);
        cout << setprecision(6);
    }
}

int main(int argc, char* argv[]) {
    // se puede pasar otro archivo como argumento
    // si el programa se corre desde src/ (boton Run de VS Code) las carpetas estan en "../"
    string base = "";
    ifstream prueba(ARCHIVO_ENTRADA);
    if (!prueba.is_open()) {
        base = "../";
    }
    prueba.close();
    string nombre = (argc > 1) ? argv[1] : base + ARCHIVO_ENTRADA;
    SALIDA_1 = base + SALIDA_1;
    SALIDA_2 = base + SALIDA_2;

    vector<Registro> validos;
    vector<Invalido> invalidos;
    BST<unsigned int> arbol;   // se construye una sola vez, al leer

    // leemos el archivo
    int leidos = leerArchivo(nombre, validos, invalidos, arbol);
    if (leidos == -1) {
        cout << "No se pudo abrir el archivo \"" << nombre << "\".\n";
        return 1;
    }

    // reporte de lectura
    cout << "\n REPORTE DE LECTURA \n";
    cout << "Registros leidos:    " << leidos << "\n";
    cout << "Registros validos:   " << validos.size() << "\n";
    cout << "Registros invalidos: " << invalidos.size() << "\n";
    for (int i = 0; i < (int)invalidos.size(); i++) {
        cout << "  - Registro #" << invalidos[i].posicion << " (linea " << invalidos[i].linea << "): "
             << invalidos[i].motivo << "\n";
    }
    cout << "IPs distintas en el BST: " << arbol.size() << "  (altura " << arbol.height() << ")\n";

    // menu
    while (true) {
        cout << "\n MENU \n"
             << "1) Ordenar de mayor a menor (MaxHeap)\n"
             << "2) Ordenar de menor a mayor (MinHeap)\n"
             << "3) Top 10 de IPs con mas registros\n"
             << "4) Buscar una IP (BST)\n"
             << "5) Salir\n";
        int opcion = leerOpcion("Opcion: ", 1, 5);
        if (opcion == -1 || opcion == 5) {
            break;
        }
        try {
            if (opcion == 1) ordenar<Mayor<Registro>>(validos, "MaxHeap", SALIDA_1);
            if (opcion == 2) ordenar<Menor<Registro>>(validos, "MinHeap", SALIDA_2);
            if (opcion == 3) top10(arbol);
            if (opcion == 4) buscar(arbol);
        } catch (exception& e) {
            // si algo falla el programa no termina
            cout << "Ocurrio un error: " << e.what() << "\n";
        }
        if (finEntrada) {
            break;
        }
    }
    cout << "Hasta luego.\n";
    return 0;
}
