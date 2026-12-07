#ifndef Casilla_h
#define Casilla_h

// estados posibles de una casilla en sondeo lineal
enum Estado { VACIA, OCUPADA, BORRADA };

template <typename T>
struct Casilla {
    T dato;
    Estado estado;

    Casilla() : estado(VACIA) {};
    Casilla(T d) : dato(d), estado(OCUPADA) {};
};

#endif /* Casilla_h */
