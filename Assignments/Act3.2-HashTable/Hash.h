#ifndef Hash_h
#define Hash_h

#include <string>

using namespace std;

// número de la matrícula sin la letra A ("A01287044" -> 1287044)
inline long long numeroMatricula(string mat) {
    return stoll(mat.substr(1));
}

// h(k) de la consigna: número de la matrícula mod m
inline int hashModulo(string mat, int m) {
    return static_cast<int>(numeroMatricula(mat) % m);
}

// mi función hash 
inline int hashPolinomial(string mat, int m) {
    long long h = 0;
    for (size_t i = 0; i < mat.size(); i++) {
        h = (h * 31 + static_cast<unsigned char>(mat[i])) % m;
    }
    return static_cast<int>(h);
}

#endif /* Hash_h */
