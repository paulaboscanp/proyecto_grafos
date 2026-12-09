#include <iostream>
#include "grafo_lista.h"

using namespace std;

int main() {
    GrafoLista<int> grafo;

    int a = grafo.agregarVertice(10);
    int b = grafo.agregarVertice(20);
    int c = grafo.agregarVertice(30);

    grafo.agregarArista(a, b, 5);
    grafo.agregarArista(b, c, 3);

    cout << "Conexion A-B: "
         << grafo.existeArista(a, b) << endl;

    cout << "Conexion B-A: "
         << grafo.existeArista(b, a) << endl;

    cout << "Conexion invalida: "
         << grafo.agregarArista(a, 99) << endl;

    cout << "Conexion duplicada: "
         << grafo.agregarArista(a, b) << endl;

    cout << "Peso negativo: "
         << grafo.agregarArista(a, c, -5) << endl;

    grafo.eliminarArista(a, b);

    cout << "Conexion A-B eliminada: "
         << !grafo.existeArista(a, b) << endl;

    cout << "Conexion B-A eliminada: "
         << !grafo.existeArista(b, a) << endl;

    GrafoLista<int> dirigido(true);

    int x = dirigido.agregarVertice(10);
    int y = dirigido.agregarVertice(20);

    dirigido.agregarArista(x, y);

    cout << "Conexion dirigida X-Y: "
         << dirigido.existeArista(x, y) << endl;

    cout << "Conexion dirigida Y-X: "
         << dirigido.existeArista(y, x) << endl;

    return 0;
}