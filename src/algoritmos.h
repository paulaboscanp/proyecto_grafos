#ifndef ALGORITMOS_H
#define ALGORITMOS_H

#include <iostream>
#include <queue>
#include <memory>
#include <list>
#include <stack>
#include <limits>

template <typename G>
std::list<int> BFS(G& grafo, int inicio) {
    std::list<int> recorrido;

    if (!grafo.existeVertice(inicio)) {
        return recorrido;
    }

    int limite = grafo.limiteIds();

    std::unique_ptr<bool[]> visitados(new bool[limite]());

    std::queue<int> cola;

    visitados[inicio] = true;
    cola.push(inicio);

    while (!cola.empty()) {
        int actual = cola.front();
        cola.pop();

        recorrido.push_back(actual);

        for (int i = 0; i < limite; i++) {
            if (grafo.existeVertice(i) &&
                !visitados[i] &&
                grafo.existeArista(actual, i)) {

                visitados[i] = true;
                cola.push(i);
            }
        }
    }

    return recorrido;
}

template <typename G>
std::list<int> DFS(G& grafo, int inicio) {
    std::list<int> recorrido;

    if (!grafo.existeVertice(inicio)) {
        return recorrido;
    }

    int limite = grafo.limiteIds();

    std::unique_ptr<bool[]> visitados(new bool[limite]());

    std::stack<int> pila;

    pila.push(inicio);
    visitados[inicio] = true;
    recorrido.push_back(inicio);

    while (!pila.empty()) {
        int actual = pila.top();
        bool encontrado = false;

        for (int i = 0; i < limite; i++) {
            if (grafo.existeVertice(i) &&
                !visitados[i] &&
                grafo.existeArista(actual, i)) {

                visitados[i] = true;
                recorrido.push_back(i);
                pila.push(i);

                encontrado = true;
                break;
            }
        }

        if (!encontrado) {
            pila.pop();
        }
    }

    return recorrido;
}

struct ResultadoCamino {
    bool encontrado;
    long long distancia;
    std::list<int> camino;
};

template <typename G>
ResultadoCamino caminoCorto(G& grafo, int origen, int destino) {
    ResultadoCamino resultado;

    resultado.encontrado = false;
    resultado.distancia = -1;

    if (!grafo.existeVertice(origen) ||
        !grafo.existeVertice(destino)) {
        return resultado;
    }

    int limite = grafo.limiteIds();

    long long infinito = std::numeric_limits<long long>::max();

    std::unique_ptr<long long[]> distancias(new long long[limite]);
    std::unique_ptr<int[]> anteriores(new int[limite]);
    std::unique_ptr<bool[]> visitados(new bool[limite]());

    for (int i = 0; i < limite; i++) {
        distancias[i] = infinito;
        anteriores[i] = -1;
    }

    distancias[origen] = 0;

    for (int i = 0; i < limite; i++) {
        int actual = -1;
        long long menor = infinito;

        for (int j = 0; j < limite; j++) {
            if (grafo.existeVertice(j) &&
                !visitados[j] &&
                distancias[j] < menor) {

                menor = distancias[j];
                actual = j;
            }
        }

        if (actual == -1) {
            break;
        }

        visitados[actual] = true;

        if (actual == destino) {
            break;
        }

        for (int j = 0; j < limite; j++) {
            if (!grafo.existeVertice(j) || visitados[j]) {
                continue;
            }

            int peso = grafo.obtenerPeso(actual, j);

            if (peso >= 0 &&
                distancias[actual] <= infinito - peso) {

                long long nuevaDistancia = distancias[actual] + peso;

                if (nuevaDistancia < distancias[j]) {
                    distancias[j] = nuevaDistancia;
                    anteriores[j] = actual;
                }
            }
        }
    }

    if (distancias[destino] == infinito) {
        return resultado;
    }

    resultado.encontrado = true;
    resultado.distancia = distancias[destino];

    int actual = destino;

    while (actual != -1) {
        resultado.camino.push_front(actual);
        actual = anteriores[actual];
    }

    return resultado;
}

#endif