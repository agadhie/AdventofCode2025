#include <iostream>
#include <fstream>
#include <string>
#include <vector>

struct Movimiento {
    char direccion; 
    int pasos;
};


std::vector<std::vector<int>> memo;

int resolverDP(const std::vector<Movimiento>& movimientos,
               int indice,
               int posicion) {

    if (indice >= movimientos.size()) return 0;

    if (memo[indice][posicion] != -1) return memo[indice][posicion];

    int pasos = movimientos[indice].pasos % 100;

    int nuevaPosicion;
    if (movimientos[indice].direccion == 'L')
        nuevaPosicion = (posicion - pasos + 100) % 100;
    else
        nuevaPosicion = (posicion + pasos) % 100;

    int suma = (nuevaPosicion == 0) ? 1 : 0;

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

    memo.assign(movimientos.size(), std::vector<int>(100, -1));

    int posicionInicial = 50;

    int resultado = resolverDP(movimientos, 0, posicionInicial);

    std::cout << "Contraseña (DP con Matriz): " << resultado << "\n";
    return 0;
}
