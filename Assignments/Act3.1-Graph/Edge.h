#ifndef Edge_h
#define Edge_h

using namespace std;

template <typename T>
struct Edge {
    T source;
    T target;
    int weight;
    Edge() : source(), target(), weight(0) {};
    Edge(T s, T t, int w = 1) : source(s), target(t), weight(w) {};
};

#endif /* Edge_h */
