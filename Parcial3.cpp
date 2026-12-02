
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

struct Nodo {
    int dato;
    Nodo* izq;
    Nodo* der;

    Nodo(int valor) {
        dato = valor;
        izq = nullptr;
        der = nullptr;
    }
};

void mostrarGrafo(int matriz[6][6], char vertices[]) {
    cout << "\nAristas del grafo:\n";

    for (int i = 0; i < 6; i++) {
        for (int j = i + 1; j < 6; j++) {
            if (matriz[i][j] == 1) {
                cout << vertices[i] << " -- " << vertices[j] << endl;
            }
        }
    }
}

void analizarGrafo(int matriz[6][6], char vertices[]) {
    int aristas = 0;

    cout << "\nCantidad de vertices: 6\n";

    for (int i = 0; i < 6; i++) {
        int grado = 0;

        for (int j = 0; j < 6; j++) {
            grado += matriz[i][j];
        }

        cout << "Grado de " << vertices[i] << ": " << grado << endl;
        aristas += grado;
    }

    cout << "Cantidad de aristas: " << aristas / 2 << endl;

    queue<int> cola;
    int distancia[6];

    for (int i = 0; i < 6; i++) {
        distancia[i] = -1;
    }

    distancia[0] = 0;
    cola.push(0);

    while (!cola.empty()) {
        int actual = cola.front();
        cola.pop();

        for (int i = 0; i < 6; i++) {
            if (matriz[actual][i] == 1 && distancia[i] == -1) {
                distancia[i] = distancia[actual] + 1;
                cola.push(i);
            }
        }
    }

    cout << "\nVertices a distancia de dos aristas desde A:\n";

    for (int i = 0; i < 6; i++) {
        if (distancia[i] == 2) {
            cout << vertices[i] << " ";
        }
    }

    cout << endl;
}

Nodo* insertar(Nodo* raiz, int valor) {
    if (raiz == nullptr) {
        return new Nodo(valor);
    }

    if (valor < raiz->dato) {
        raiz->izq = insertar(raiz->izq, valor);
    }
    else {
        raiz->der = insertar(raiz->der, valor);
    }

    return raiz;
}

void preorden(Nodo* raiz) {
    if (raiz == nullptr) return;

    cout << raiz->dato << " ";
    preorden(raiz->izq);
    preorden(raiz->der);
}

void inorden(Nodo* raiz) {
    if (raiz == nullptr) return;

    inorden(raiz->izq);
    cout << raiz->dato << " ";
    inorden(raiz->der);
}

void postorden(Nodo* raiz) {
    if (raiz == nullptr) return;

    postorden(raiz->izq);
    postorden(raiz->der);
    cout << raiz->dato << " ";
}

int EncontrarMaximo(int datos[], int n, int i, int mayor) {
    cout << "Llamada: i = " << i
         << ", mayor = " << mayor << endl;

    if (i == n) {
        cout << "Caso base. Retorna: " << mayor << endl;
        return mayor;
    }

    cout << "Evaluando: " << datos[i] << endl;

    if (datos[i] > mayor) {
        mayor = datos[i];
    }

    int resultado = EncontrarMaximo(datos, n, i + 1, mayor);

    cout << "Retornando: " << resultado << endl;

    return resultado;
}


void generarOrdenBalanceado(vector<int>& valores, int inicio,
                            int fin, vector<int>& orden) {
    if (inicio > fin) {
        return;
    }

    int medio = (inicio + fin) / 2;

    orden.push_back(valores[medio]);

    generarOrdenBalanceado(valores, inicio, medio - 1, orden);
    generarOrdenBalanceado(valores, medio + 1, fin, orden);
}

void liberarArbol(Nodo* raiz) {
    if (raiz == nullptr) return;

    liberarArbol(raiz->izq);
    liberarArbol(raiz->der);

    delete raiz;
}

int main() {

    cout << "\n=== PARTE I ===\n";

    char vertices[6] = {'A', 'B', 'C', 'D', 'E', 'F'};

    int matriz[6][6] = {
        {0, 1, 1, 0, 0, 0},
        {1, 0, 0, 1, 1, 0},
        {1, 0, 0, 0, 1, 1},
        {0, 1, 0, 0, 0, 1},
        {0, 1, 1, 0, 0, 0},
        {0, 0, 1, 1, 0, 0}
    };

    mostrarGrafo(matriz, vertices);
    analizarGrafo(matriz, vertices);

    cout << "\n=== PARTE II ===\n";

    int valoresBST[] = {
        500, 100, 1500, 20, 300, 1000,
        2500, 5, 200, 400, 600
    };

    Nodo* raiz = nullptr;

    for (int i = 0; i < 11; i++) {
        raiz = insertar(raiz, valoresBST[i]);
    }

    cout << "\nRecorrido Preorden:\n";
    preorden(raiz);

    cout << "\n\nRecorrido Inorden:\n";
    inorden(raiz);

    cout << "\n\nRecorrido Postorden:\n";
    postorden(raiz);

    cout << endl;

    cout << "\n=== PARTE III ===\n";

    int datos[] = {15, 8, 32, 21, 45, 12};
    int n = 6;

    cout << "\nLlamadas recursivas:\n";

    int maximo = EncontrarMaximo(datos, n, 1, datos[0]);

    cout << "\nEl valor maximo es: " << maximo << endl;

    cout << "\n=== PARTE IV ===\n";

    int originales[] = {
        100, 500, 1000, 2000, 5000,
        10000, 20000, 50000, 100000
    };

    Nodo* desbalanceado = nullptr;

    cout << "\nArbol original:\n";

    for (int i = 0; i < 9; i++) {
        desbalanceado = insertar(desbalanceado, originales[i]);
    }

    cout << "Preorden: ";
    preorden(desbalanceado);

    cout << "\nInorden: ";
    inorden(desbalanceado);

    vector<int> valores = {
        100, 500, 1000, 2000, 5000,
        10000, 20000, 50000, 100000
    };

    vector<int> orden;

    generarOrdenBalanceado(valores, 0, 8, orden);

    cout << "\n\nNueva secuencia de insercion:\n";

    for (int valor : orden) {
        cout << valor << " ";
    }

    Nodo* balanceado = nullptr;

    for (int valor : orden) {
        balanceado = insertar(balanceado, valor);
    }

    cout << "\n\nArbol optimizado:\n";

    cout << "Preorden: ";
    preorden(balanceado);

    cout << "\nInorden: ";
    inorden(balanceado);

    cout << "\nPostorden: ";
    postorden(balanceado);

    cout << endl;

    liberarArbol(raiz);
    liberarArbol(desbalanceado);
    liberarArbol(balanceado);

    return 0;
}