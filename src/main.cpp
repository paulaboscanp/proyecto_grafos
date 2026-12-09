#include <iostream>
#include <string>
#include "grafo_lista.h"

using namespace std;

int main() {
    GrafoLista<int> grafo;

    grafo.agregarVertice(10);
    grafo.agregarVertice(20);
    grafo.agregarVertice(30);

    cout << "Orden del grafo: " << grafo.orden() << endl;

    Nodo<int>* encontrado = grafo.buscarVertice(1);

    if (encontrado != nullptr) {
        cout << "Vertice encontrado: "
             << encontrado->dato << endl;
    }

    if (grafo.buscarVertice(99) == nullptr) {
        cout << "Vertice no encontrado" << endl;
    }

    GrafoLista<string> ciudades;

    ciudades.agregarVertice("Maracaibo");
    ciudades.agregarVertice("Caracas");

    cout << "Orden del grafo de ciudades: "
         << ciudades.orden() << endl;

    return 0;
}