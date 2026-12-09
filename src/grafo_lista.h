#ifndef GRAFO_LISTA_H
#define GRAFO_LISTA_H

#include "nodo.h"
#include <limits>
#include <stdexcept>

template <typename T>
class GrafoLista {
private:
    Nodo<T>* primero;
    int cantidad;
    int siguienteId;
    bool dirigido;

public:
    GrafoLista(bool dirigido = false) {
        primero = nullptr;
        cantidad = 0;
        siguienteId = 0;
        this->dirigido = dirigido;
    }

    GrafoLista(const GrafoLista&) = delete;
    GrafoLista& operator=(const GrafoLista&) = delete;

    ~GrafoLista() {
        while (primero != nullptr) {
            Nodo<T>* actual = primero;
            primero = primero->siguiente;

            while (actual->adyacentes != nullptr) {
                Arista* arista = actual->adyacentes;
                actual->adyacentes = arista->siguiente;
                delete arista;
            }

            delete actual;
        }
    }

    int agregarVertice(const T& dato) {
        if (siguienteId == std::numeric_limits<int>::max()) {
            throw std::overflow_error("Limite de vertices alcanzado");
        }

        Nodo<T>* nuevo = new Nodo<T>(siguienteId, dato);

        if (primero == nullptr) {
            primero = nuevo;
        } else {
            Nodo<T>* actual = primero;

            while (actual->siguiente != nullptr) {
                actual = actual->siguiente;
            }

            actual->siguiente = nuevo;
        }

        cantidad++;
        siguienteId++;

        return nuevo->id;
    }

    Nodo<T>* buscarVertice(int id) {
        Nodo<T>* actual = primero;

        while (actual != nullptr) {
            if (actual->id == id) {
                return actual;
            }

            actual = actual->siguiente;
        }

        return nullptr;
    }

    int orden() const {
        return cantidad;
    }

    bool existeArista(int origen, int destino) {
    Nodo<T>* nodo = buscarVertice(origen);

    if (nodo == nullptr) {
        return false;
    }

    Arista* actual = nodo->adyacentes;

    while (actual != nullptr) {
        if (actual->destino == destino) {
            return true;
        }

        actual = actual->siguiente;
    }

        return false;
    }

    bool agregarArista(int origen, int destino, int peso = 1) {
        Nodo<T>* a = buscarVertice(origen);
        Nodo<T>* b = buscarVertice(destino);

        if (a == nullptr || b == nullptr || peso < 0) {
            return false;
        }

        if (existeArista(origen, destino)) {
            return false;
        }

        Arista* nueva = new Arista(destino, peso);
        Arista* inversa = nullptr;

        if (!dirigido && origen != destino) {
            try {
                inversa = new Arista(origen, peso);
            } catch (...) {
                delete nueva;
                throw;
            }
        }

        nueva->siguiente = a->adyacentes;
        a->adyacentes = nueva;

        if (inversa != nullptr) {
            inversa->siguiente = b->adyacentes;
            b->adyacentes = inversa;
        }

        return true;
    }

    bool eliminarArista(int origen, int destino) {
    Nodo<T>* nodo = buscarVertice(origen);

    if (nodo == nullptr) {
        return false;
    }

    Arista* actual = nodo->adyacentes;
    Arista* anterior = nullptr;

    while (actual != nullptr) {
        if (actual->destino == destino) {
            if (anterior == nullptr) {
                nodo->adyacentes = actual->siguiente;
            } else {
                anterior->siguiente = actual->siguiente;
            }

            delete actual;

            if (!dirigido && origen != destino) {
                eliminarArista(destino, origen);
            }

            return true;
        }

        anterior = actual;
        actual = actual->siguiente;
    }

        return false;
    }
};

#endif