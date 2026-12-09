#ifndef NODO_H
#define NODO_H

struct Arista {
    int destino;
    int peso;
    Arista* siguiente;

    Arista(int destino, int peso) {
        this->destino = destino;
        this->peso = peso;
        siguiente = nullptr;
    }
};

template <typename T>
struct Nodo {
    int id;
    T dato;
    Arista* adyacentes;
    Nodo<T>* siguiente;

    Nodo(int id, const T& dato)
        : id(id), dato(dato) {
        adyacentes = nullptr;
        siguiente = nullptr;
    }
};

#endif