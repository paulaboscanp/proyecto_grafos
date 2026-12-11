#include <iostream>
#include <string>
#include "grafos.h"

using namespace std;

int main() {
    GrafoMatriz<int> grafo;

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
         << grafo.agregarArista(a, 150) << endl;

    cout << "Conexion duplicada: "
         << grafo.agregarArista(a, b) << endl;

    cout << "Peso negativo: "
         << grafo.agregarArista(a, c, -5) << endl;

    cout << "Peso cero: "
         << grafo.agregarArista(a, c, 0) << endl;

    grafo.eliminarArista(a, b);

    cout << "Conexion A-B eliminada: "
         << !grafo.existeArista(a, b) << endl;

    cout << "Conexion B-A eliminada: "
         << !grafo.existeArista(b, a) << endl;

    GrafoMatriz<int> dirigido(100, true);

    int x = dirigido.agregarVertice(10);
    int y = dirigido.agregarVertice(20);

    dirigido.agregarArista(x, y);

    cout << "Conexion dirigida X-Y: "
         << dirigido.existeArista(x, y) << endl;

    cout << "Conexion dirigida Y-X: "
         << dirigido.existeArista(y, x) << endl;


GrafoLista<int> listaBFS;
GrafoMatriz<int> matrizBFS;

    for (int i = 0; i < 6; i++) {
        listaBFS.agregarVertice(i);
        matrizBFS.agregarVertice(i);
    }

    listaBFS.agregarArista(0, 1);
    listaBFS.agregarArista(0, 2);
    listaBFS.agregarArista(1, 3);
    listaBFS.agregarArista(1, 4);
    listaBFS.agregarArista(2, 5);

    matrizBFS.agregarArista(0, 1);
    matrizBFS.agregarArista(0, 2);
    matrizBFS.agregarArista(1, 3);
    matrizBFS.agregarArista(1, 4);
    matrizBFS.agregarArista(2, 5);

    cout << "\nBFS lista: ";

    for (int id : BFS(listaBFS, 0)) {
        cout << id << " ";
    }

    cout << "\nBFS matriz: ";

    for (int id : BFS(matrizBFS, 0)) {
        cout << id << " ";
    }

    cout << endl;     

        cout << "\nDFS lista: ";

    for (int id : DFS(listaBFS, 0)) {
        cout << id << " ";
    }

    cout << "\nDFS matriz: ";

    for (int id : DFS(matrizBFS, 0)) {
        cout << id << " ";
    }

    cout << endl;

    listaBFS.agregarArista(0, 5, 10);
    matrizBFS.agregarArista(0, 5, 10);

    ResultadoCamino resultadoLista = caminoCorto(listaBFS, 0, 5);

    if (resultadoLista.encontrado) {
        cout << "\nCamino corto lista: ";

        for (int id : resultadoLista.camino) {
            cout << id << " ";
        }

        cout << "\nDistancia: "
             << resultadoLista.distancia << endl;
    }

    ResultadoCamino resultadoMatriz = caminoCorto(matrizBFS, 0, 5);

    if (resultadoMatriz.encontrado) {
        cout << "\nCamino corto matriz: ";

        for (int id : resultadoMatriz.camino) {
            cout << id << " ";
        }

        cout << "\nDistancia: "
             << resultadoMatriz.distancia << endl;
    }

        GrafoLista<string> ciudades;

        int ciudad1 = ciudades.agregarVertice("Maracaibo");
        int ciudad2 = ciudades.agregarVertice("Caracas");

        ciudades.agregarArista(ciudad1, ciudad2);

        cout << "\nGrafo de ciudades: ";
        cout << ciudades.obtenerDato(ciudad1) << " - ";
        cout << ciudades.obtenerDato(ciudad2) << endl;

        GrafoMatriz<double> decimales;

        int decimal1 = decimales.agregarVertice(2.5);
        int decimal2 = decimales.agregarVertice(4.8);

        decimales.agregarArista(decimal1, decimal2);

        cout << "Grafo de decimales: ";
        cout << decimales.obtenerDato(decimal1) << " - ";
        cout << decimales.obtenerDato(decimal2) << endl;

    return 0;
}