#include <iostream>
#include <string>
#include "grafo_matriz.h"

using namespace std;

int main() {
    GrafoMatriz<int> grafo;

    grafo.agregarVertice(10);
    grafo.agregarVertice(20);
    grafo.agregarVertice(30);

    cout << "Orden del grafo: "
         << grafo.orden() << endl;

    const int* encontrado = grafo.buscarVertice(1);

    if (encontrado != nullptr) {
        cout << "Vertice encontrado: "
             << *encontrado << endl;
    }

    cout << "Indice negativo: "
         << grafo.existeVertice(-1) << endl;

    cout << "Indice fuera de rango: "
         << grafo.existeVertice(150) << endl;

    GrafoMatriz<string> ciudades;

    ciudades.agregarVertice("Maracaibo");
    ciudades.agregarVertice("Caracas");

    cout << "Orden del grafo de ciudades: "
         << ciudades.orden() << endl;

    GrafoMatriz<int> pequeno(2);

    pequeno.agregarVertice(10);
    pequeno.agregarVertice(20);

    try {
        pequeno.agregarVertice(30);
    } catch (const overflow_error& error) {
        cout << error.what() << endl;
    }

    return 0;
}