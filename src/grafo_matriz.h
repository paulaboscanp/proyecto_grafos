#ifndef GRAFO_MATRIZ_H
#define GRAFO_MATRIZ_H

#include <iostream>
#include <limits>
#include <stdexcept>
#include <memory>

template <typename T>
class GrafoMatriz {
private:
    T** vertices;
    int** matriz;
    int cantidad;
    int capacidad;
    bool dirigido;

public:
    GrafoMatriz(int capacidad = 100, bool dirigido = false) {
        if (capacidad <= 0) {
            throw std::invalid_argument("Capacidad invalida");
        }

        if (capacidad > 5000) {
            throw std::length_error("Capacidad demasiado grande");
        }

        this->capacidad = capacidad;
        this->dirigido = dirigido;
        cantidad = 0;

        vertices = new T*[capacidad]();
        matriz = nullptr;

        try {
            matriz = new int*[capacidad]();

            for (int i = 0; i < capacidad; i++) {
                matriz[i] = new int[capacidad];

                for (int j = 0; j < capacidad; j++) {
                    matriz[i][j] = -1;
                }
            }
        } catch (...) {
            if (matriz != nullptr) {
                for (int i = 0; i < capacidad; i++) {
                    delete[] matriz[i];
                }

                delete[] matriz;
            }

            delete[] vertices;
            throw;
        }
    }

    GrafoMatriz(const GrafoMatriz&) = delete;
    GrafoMatriz& operator=(const GrafoMatriz&) = delete;

    ~GrafoMatriz() {
        for (int i = 0; i < capacidad; i++) {
            delete vertices[i];
            delete[] matriz[i];
        }

        delete[] vertices;
        delete[] matriz;
    }

    int agregarVertice(const T& dato) {
        for (int i = 0; i < capacidad; i++) {
            if (vertices[i] == nullptr) {
                vertices[i] = new T(dato);
                cantidad++;

                return i;
            }
        }

        throw std::overflow_error("Matriz llena");
    }

    bool existeVertice(int id) const {
        if (id < 0 || id >= capacidad) {
            return false;
        }

        return vertices[id] != nullptr;
    }

    private:
    const T* buscarVertice(int id) const {
        if (!existeVertice(id)) {
            return nullptr;
        }

        return vertices[id];
    }


    public:
    int orden() const {
        return cantidad;
    }

    bool existeArista(int origen, int destino) const {
        if (!existeVertice(origen) || !existeVertice(destino)) {
            return false;
        }

        return matriz[origen][destino] != -1;
    }

    bool agregarArista(int origen, int destino, int peso = 1) {
        if (!existeVertice(origen) || !existeVertice(destino)) {
            return false;
        }

        if (peso < 0 || existeArista(origen, destino)) {
            return false;
        }

        matriz[origen][destino] = peso;

        if (!dirigido) {
            matriz[destino][origen] = peso;
        }

        return true;
    }

    bool eliminarArista(int origen, int destino) {
        if (!existeArista(origen, destino)) {
            return false;
        }

        matriz[origen][destino] = -1;

        if (!dirigido) {
            matriz[destino][origen] = -1;
        }

        return true;
    }

    bool eliminarVertice(int id) {
        if (!existeVertice(id)) {
            return false;
        }

        for (int i = 0; i < capacidad; i++) {
            matriz[id][i] = -1;
            matriz[i][id] = -1;
        }

        delete vertices[id];
        vertices[id] = nullptr;

        cantidad--;

        return true;
    }

    int grado(int id) const {
        if (!existeVertice(id)) {
            return -1;
        }

        long long contador = 0;

        for (int i = 0; i < capacidad; i++) {
            if (matriz[id][i] != -1) {
                contador++;

                if (!dirigido && i == id) {
                    contador++;
                }
            }
        }

        if (contador > std::numeric_limits<int>::max()) {
            throw std::overflow_error("Grado fuera de limite");
        }

        return static_cast<int>(contador);
    }

    int obtenerPeso(int origen, int destino) const {
        if (!existeArista(origen, destino)) {
            return -1;
        }

        return matriz[origen][destino];
    }

    void mostrar() const {
        std::cout << "ID\t";

        for (int i = 0; i < capacidad; i++) {
            if (existeVertice(i)) {
                std::cout << i << "\t";
            }
        }

        std::cout << std::endl;

        for (int i = 0; i < capacidad; i++) {
            if (existeVertice(i)) {
                std::cout << i << "\t";

                for (int j = 0; j < capacidad; j++) {
                    if (existeVertice(j)) {
                        std::cout << matriz[i][j] << "\t";
                    }
                }

                std::cout << std::endl;
            }
        }
    }

    int limiteIds() const {
        return capacidad;
    }

    T obtenerDato(int id) const {
        if (!existeVertice(id)) {
            throw std::out_of_range("Vertice inexistente");
        }

        return *vertices[id];
    }

    bool tieneEspacio(int cantidadNueva) const {
        return cantidadNueva >= 0 &&
            cantidadNueva <= capacidad - cantidad;
    }

};

#endif