#include <iostream>
#include <fstream>
#include <string>
#include <vector>

struct Movimiento {
    char direccion; // 'L' o 'R'
    int pasos;
};

// Sustituimos el unordered_map por una matriz global o dinámica
// El tamaño es [número de movimientos][100 posiciones]
// Usamos -1 para indicar que el estado no ha sido calculado
std::vector<std::vector<int>> memo;

int resolverDP(const std::vector<Movimiento>& movimientos,
               int indice,
               int posicion) {

    // Caso base: se terminaron los movimientos
    if (indice >= movimientos.size()) return 0;

    // ESTRUCTURA DE MEMOIZACIÓN: Acceso directo por índice en lugar de Hash
    if (memo[indice][posicion] != -1) return memo[indice][posicion];

    int pasos = movimientos[indice].pasos % 100;

    int nuevaPosicion;
    if (movimientos[indice].direccion == 'L')
        nuevaPosicion = (posicion - pasos + 100) % 100;
    else
        nuevaPosicion = (posicion + pasos) % 100;

    int suma = (nuevaPosicion == 0) ? 1 : 0;

    // Guardamos en la matriz y retornamos
    return memo[indice][posicion] = suma + resolverDP(movimientos, indice + 1, nuevaPosicion);
}

int main() {
    std::ifstream archivo("input.txt");
    if (!archivo.is_open()) {
        std::cerr << "No se pudo abrir input.txt\n";
        return 1;
    }

    std::vector<Movimiento> movimientos;
    std::string linea;

    while (std::getline(archivo, linea)) {
        if (linea.empty()) continue;
        movimientos.push_back({ linea[0], std::stoi(linea.substr(1)) });
    }

    // Inicializamos la matriz de memoización con -1
    // Tamaño: Cantidad de movimientos x 100 posiciones posibles
    memo.assign(movimientos.size(), std::vector<int>(100, -1));

    int posicionInicial = 50;

    int resultado = resolverDP(movimientos, 0, posicionInicial);

    std::cout << "Contraseña (DP con Matriz): " << resultado << "\n";
    return 0;
}
