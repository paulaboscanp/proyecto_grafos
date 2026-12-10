#ifndef ALGORITMOS_H
#define ALGORITMOS_H

#include <iostream>
#include <queue>
#include <memory>
#include <list>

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

#endif