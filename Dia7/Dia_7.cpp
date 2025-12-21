#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <fstream>
#include <stack>

using namespace std;

// Estructura para las coordenadas
struct Pos {
    int r, c;
    bool operator<(const Pos& o) const {
        return (r != o.r) ? r < o.r : c < o.c;
    }
};

// Usamos una pila manual en lugar de recursión para evitar el "Illegal Instruction"
// Esto sigue la lógica de Divide y Vencerás pero gestiona la memoria en el Heap.
void resolver_tachyon() {
    ifstream file("input");
    vector<string> grid;
    string linea;

    while (getline(file, linea)) {
        if (!linea.empty()) grid.push_back(linea);
    }
    file.close();

    if (grid.empty()) return;

    int filas = grid.size();
    int columnas = grid[0].size();
    set<Pos> splitters_golpeados;

    // Pila para procesar los rayos (Simulación de recursión)
    struct Rayo { int fila; int col; };
    stack<Rayo> rayos;

    // 1. Encontrar inicio 'S'
    int s_col = -1;
    for (int j = 0; j < columnas; ++j) {
        if (grid[0][j] == 'S') { s_col = j; break; }
    }

    if (s_col != -1) rayos.push({1, s_col});

    // 2. Procesar rayos (Bucle principal)
    while (!rayos.empty()) {
        Rayo actual = rayos.top();
        rayos.pop();

        if (actual.col < 0 || actual.col >= columnas) continue;

        // El rayo viaja hacia abajo
        for (int r = actual.fila; r < filas; ++r) {
            if (grid[r][actual.col] == '^') {
                Pos p = {r, actual.col};
               
                // Si es un splitter nuevo, dividimos el problema
                if (splitters_golpeados.find(p) == splitters_golpeados.end()) {
                    splitters_golpeados.insert(p);
                   
                    // DIVIDE: Añadimos dos nuevos subproblemas a la pila
                    rayos.push({r + 1, actual.col - 1});
                    rayos.push({r + 1, actual.col + 1});
                }
                // VENCER: Este rayo termina aquí
                break;
            }
        }
    }

    cout << "Total de veces que el rayo se divide: " << splitters_golpeados.size() << endl;
}

int main() {
    resolver_tachyon();
    return 0;
}
