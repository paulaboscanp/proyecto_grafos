#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include "grafos.h"

using namespace std;

int leerEntero(string mensaje) {
    string entrada;
    int numero;
    char extra;

    while (true) {
        cout << mensaje;

        if (!getline(cin, entrada)) {
            throw runtime_error("Fin de entrada");
        }

        stringstream lectura(entrada);

        if (lectura >> numero && !(lectura >> extra)) {
            return numero;
        }

        cout << "Entrada invalida." << endl;
    }
}

void mostrarRecorrido(const list<int>& recorrido) {
    if (recorrido.empty()) {
        cout << "No hay recorrido disponible.";
    } else {
        for (int id : recorrido) {
            cout << id << " ";
        }
    }

    cout << endl;
}

template <typename G>
void cargarEjemplo(G& grafo) {
    ifstream archivo("bin/datos.txt");

    if (!archivo) {
        cout << "No se pudo abrir el archivo." << endl;
        return;
    }

    if (grafo.orden() != 0) {
        cout << "El grafo debe estar vacio." << endl;
        return;
    }

    string dato;
    int cantidad;

    if (!(archivo >> cantidad) ||
        cantidad <= 0 ||
        cantidad > 100) {
        cout << "Cantidad invalida." << endl;
        return;
    }

    if (cantidad > grafo.limiteIds() && grafo.orden() == 0) {
        // La lista puede crecer dinamicamente.
    }

    if (!grafo.tieneEspacio(cantidad)) {
        cout << "No hay espacio suficiente." << endl;
        return;
    }

    int ids[100];

    for (int i = 0; i < cantidad; i++) {
        if (!(archivo >> dato)) {
            cout << "Datos incompletos." << endl;
            return;
        }

        ids[i] = grafo.agregarVertice(dato);
    }

    int origen, destino, peso;

    while (archivo >> origen >> destino >> peso) {
        if (origen >= 0 && origen < cantidad &&
            destino >= 0 && destino < cantidad) {

            grafo.agregarArista(
                ids[origen], ids[destino], peso
            );
        }
    }

    cout << "Datos cargados." << endl;
}

template <typename G>
void menu(G& grafo) {
    int opcion;

    do {
        cout << "\n===== MENU DE GRAFOS =====" << endl;
        cout << "1. Agregar vertice" << endl;
        cout << "2. Agregar arista" << endl;
        cout << "3. Eliminar vertice" << endl;
        cout << "4. Eliminar arista" << endl;
        cout << "5. Buscar vertice" << endl;
        cout << "6. Buscar arista" << endl;
        cout << "7. Mostrar grafo" << endl;
        cout << "8. Orden del grafo" << endl;
        cout << "9. Grado de un vertice" << endl;
        cout << "10. Recorrido BFS" << endl;
        cout << "11. Recorrido DFS" << endl;
        cout << "12. Camino mas corto" << endl;
        cout << "13. Cargar datos de ejemplo" << endl;
        cout << "0. Volver" << endl;

        opcion = leerEntero("Seleccione: ");

        int id, origen, destino, peso;
        string dato;

        try {
            switch (opcion) {
                case 1:
                    cout << "Dato: ";
                    getline(cin, dato);

                    id = grafo.agregarVertice(dato);

                    cout << "Vertice agregado. ID: "
                         << id << endl;
                    break;

                case 2:
                    origen = leerEntero("Origen: ");
                    destino = leerEntero("Destino: ");
                    peso = leerEntero("Peso: ");

                    if (grafo.agregarArista(
                        origen, destino, peso)) {
                        cout << "Arista agregada." << endl;
                    } else {
                        cout << "Arista invalida o duplicada."
                             << endl;
                    }
                    break;

                case 3:
                    id = leerEntero("ID del vertice: ");

                    if (grafo.eliminarVertice(id)) {
                        cout << "Vertice eliminado." << endl;
                    } else {
                        cout << "Vertice inexistente." << endl;
                    }
                    break;

                case 4:
                    origen = leerEntero("Origen: ");
                    destino = leerEntero("Destino: ");

                    if (grafo.eliminarArista(origen, destino)) {
                        cout << "Arista eliminada." << endl;
                    } else {
                        cout << "Arista inexistente." << endl;
                    }
                    break;

                case 5:
                    id = leerEntero("ID del vertice: ");

                    if (grafo.existeVertice(id)) {
                        cout << "Dato: "
                             << grafo.obtenerDato(id) << endl;
                    } else {
                        cout << "Vertice inexistente." << endl;
                    }
                    break;

                case 6:
                    origen = leerEntero("Origen: ");
                    destino = leerEntero("Destino: ");

                    if (grafo.existeArista(origen, destino)) {
                        cout << "Peso: "
                             << grafo.obtenerPeso(origen, destino)
                             << endl;
                    } else {
                        cout << "Arista inexistente." << endl;
                    }
                    break;

                case 7:
                    cout << "\nVertices:" << endl;

                    for (int i = 0; i < grafo.limiteIds(); i++) {
                        if (grafo.existeVertice(i)) {
                            cout << i << ": "
                                 << grafo.obtenerDato(i) << endl;
                        }
                    }

                    cout << "\nAdyacencias:" << endl;
                    grafo.mostrar();
                    break;

                case 8:
                    cout << "Orden: "
                         << grafo.orden() << endl;
                    break;

                case 9:
                    id = leerEntero("ID del vertice: ");

                    if (grafo.existeVertice(id)) {
                        cout << "Grado: "
                             << grafo.grado(id) << endl;
                    } else {
                        cout << "Vertice inexistente." << endl;
                    }
                    break;

                case 10:
                    id = leerEntero("Vertice inicial: ");

                    cout << "BFS: ";
                    mostrarRecorrido(BFS(grafo, id));
                    break;

                case 11:
                    id = leerEntero("Vertice inicial: ");

                    cout << "DFS: ";
                    mostrarRecorrido(DFS(grafo, id));
                    break;

                case 12: {
                    origen = leerEntero("Origen: ");
                    destino = leerEntero("Destino: ");

                    ResultadoCamino resultado =
                        caminoCorto(grafo, origen, destino);

                    if (resultado.encontrado) {
                        cout << "Camino: ";
                        mostrarRecorrido(resultado.camino);

                        cout << "Distancia: "
                             << resultado.distancia << endl;
                    } else {
                        cout << "No existe un camino." << endl;
                    }
                    break;
                }

                case 13:
                    cargarEjemplo(grafo);
                    break;

                case 0:
                    cout << "Volviendo al menu principal."
                         << endl;
                    break;

                default:
                    cout << "Opcion invalida." << endl;
            }
        } catch (const exception& error) {
            if (!cin) {
                throw;
            }

            cout << "Error: " << error.what() << endl;
        }

    } while (opcion != 0);
}

int main() {
    int opcion;

    try {
        do {
            cout << "\n===== LIBRERIA DE GRAFOS =====" << endl;
            cout << "1. Lista de adyacencia" << endl;
            cout << "2. Matriz de adyacencia" << endl;
            cout << "0. Salir" << endl;

            opcion = leerEntero("Seleccione: ");

            if (opcion == 0) {
                cout << "Programa finalizado." << endl;
                break;
            }

            if (opcion != 1 && opcion != 2) {
                cout << "Opcion invalida." << endl;
                continue;
            }

            cout << "\n1. Grafo no dirigido" << endl;
            cout << "2. Grafo dirigido" << endl;

            int tipo = leerEntero("Seleccione: ");

            if (tipo != 1 && tipo != 2) {
                cout << "Tipo invalido." << endl;
                continue;
            }

            bool dirigido = (tipo == 2);

            try {
                if (opcion == 1) {
                    GrafoLista<string> grafo(dirigido);
                    menu(grafo);
                } else {
                    int capacidad =
                        leerEntero("Capacidad de la matriz: ");

                    GrafoMatriz<string> grafo(
                        capacidad, dirigido
                    );

                    menu(grafo);
                }
            } catch (const exception& error) {
                if (!cin) {
                    throw;
                }

                cout << "Error: " << error.what() << endl;
            }

        } while (opcion != 0);

    } catch (const exception& error) {
        cout << "\n" << error.what() << endl;
    }

    return 0;
}