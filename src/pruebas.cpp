#include <iostream>
#include <cassert>
#include <string>
#include <limits>
#include "grafos.h"

using namespace std;

struct Persona {
    string nombre;
    int edad;

    Persona(string nombre, int edad)
        : nombre(nombre), edad(edad) {
    }
};

template <typename G>
void probarGrafo(G& grafo) {
    assert(grafo.orden() == 0);
    assert(BFS(grafo, 0).empty());
    assert(DFS(grafo, 0).empty());

    int a = grafo.agregarVertice(10);
    int b = grafo.agregarVertice(20);
    int c = grafo.agregarVertice(30);
    int d = grafo.agregarVertice(40);

    assert(grafo.orden() == 4);

    assert(!grafo.existeVertice(-1));
    assert(!grafo.existeVertice(99999));

    assert(!grafo.agregarArista(a, -1));
    assert(!grafo.agregarArista(a, 99999));
    assert(!grafo.agregarArista(a, b, -5));

    assert(grafo.agregarArista(a, b, 0));
    assert(grafo.agregarArista(b, c, 5));
    assert(grafo.agregarArista(a, c, 10));

    assert(!grafo.agregarArista(a, b));
    assert(grafo.existeArista(b, a));

    assert(grafo.obtenerPeso(a, b) == 0);
    assert(grafo.grado(a) == 2);

    assert(BFS(grafo, a).size() == 3);
    assert(DFS(grafo, a).size() == 3);

    ResultadoCamino resultado = caminoCorto(grafo, a, c);

    assert(resultado.encontrado);
    assert(resultado.distancia == 5);

    assert(!caminoCorto(grafo, a, d).encontrado);
    assert(!caminoCorto(grafo, a, -1).encontrado);
    assert(caminoCorto(grafo, a, a).distancia == 0);

    assert(grafo.agregarArista(a, a));
    assert(grafo.grado(a) == 4);
    assert(grafo.eliminarArista(a, a));

    assert(grafo.eliminarArista(a, c));
    assert(!grafo.existeArista(a, c));
    assert(!grafo.existeArista(c, a));

    assert(grafo.eliminarVertice(b));
    assert(!grafo.existeVertice(b));
    assert(!grafo.existeArista(a, b));

    assert(grafo.orden() == 3);

    assert(grafo.obtenerDato(a) == 10);

    bool error = false;

    try {
        grafo.obtenerDato(-1);
    } catch (const out_of_range&) {
        error = true;
    }

    assert(error);
}

template <typename G>
void probarDirigido(G& grafo) {
    int a = grafo.agregarVertice(1);
    int b = grafo.agregarVertice(2);
    int c = grafo.agregarVertice(3);

    int peso = numeric_limits<int>::max();

    grafo.agregarArista(a, b, peso);
    grafo.agregarArista(b, c, peso);

    assert(!grafo.existeArista(b, a));

    ResultadoCamino resultado = caminoCorto(grafo, a, c);

    assert(resultado.encontrado);
    assert(resultado.distancia == 2LL * peso);

    assert(!caminoCorto(grafo, c, a).encontrado);
}

int main() {
    GrafoLista<int> lista;
    GrafoMatriz<int> matriz;

    probarGrafo(lista);
    probarGrafo(matriz);

    cout << "Validaciones de lista y matriz correctas" << endl;

    GrafoLista<int> listaDirigida(true);
    GrafoMatriz<int> matrizDirigida(10, true);

    probarDirigido(listaDirigida);
    probarDirigido(matrizDirigida);

    cout << "Grafos dirigidos y overflow correctos" << endl;

    GrafoLista<Persona> personasLista;
    GrafoMatriz<Persona> personasMatriz;

    int a = personasLista.agregarVertice(Persona("Ana", 20));
    int b = personasMatriz.agregarVertice(Persona("Luis", 21));

    assert(personasLista.obtenerDato(a).nombre == "Ana");
    assert(personasMatriz.obtenerDato(b).nombre == "Luis");

    personasLista.mostrar();
    personasMatriz.mostrar();

    cout << "Tipos personalizados correctos" << endl;

    GrafoMatriz<int> pequena(1);

    pequena.agregarVertice(10);

    bool error = false;

    try {
        pequena.agregarVertice(20);
    } catch (const overflow_error&) {
        error = true;
    }

    assert(error);

    error = false;

    try {
        GrafoMatriz<int> invalida(0);
    } catch (const invalid_argument&) {
        error = true;
    }

    assert(error);

    error = false;

    try {
        GrafoMatriz<int> grande(5001);
    } catch (const length_error&) {
        error = true;
    }

    assert(error);

    cout << "Validaciones de capacidad correctas" << endl;

    cout << "Todas las pruebas correctas" << endl;

    return 0;
}