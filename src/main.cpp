#include <iostream>
#include <string>
#include "nodo.h"

using namespace std;

int main() {
    Nodo<int> nodo1(0, 10);
    Nodo<string> nodo2(1, "Maracaibo");
    Nodo<char> nodo3(2, 'A');

    cout << nodo1.dato << endl;
    cout << nodo2.dato << endl;
    cout << nodo3.dato << endl;

    return 0;
}