#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>

// Genera una clave única para el estado dinámico (índice y posición del dial)
long long claveEstado(int indice, int posicion) {
    return (static_cast<long long>(indice) << 7) | posicion;
}

struct Movimiento {
    char direccion; // 'L' o 'R'
    int pasos;
};

int resolverDP(const std::vector<Movimiento>& movimientos,
               int indice,
               int posicion,
               std::unordered_map<long long, int>& memo) {

    if (indice >= movimientos.size()) return 0;

    long long clave = claveEstado(indice, posicion);
    if (memo.count(clave)) return memo[clave];

    int pasos = movimientos[indice].pasos % 100;

    int nuevaPosicion;
    if (movimientos[indice].direccion == 'L')
        nuevaPosicion = (posicion - pasos + 100) % 100;
    else
        nuevaPosicion = (posicion + pasos) % 100;

    int suma = (nuevaPosicion == 0) ? 1 : 0;

    return memo[clave] = suma + resolverDP(movimientos, indice + 1, nuevaPosicion, memo);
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

    std::unordered_map<long long, int> memo;
    int posicionInicial = 50;

    int resultado = resolverDP(movimientos, 0, posicionInicial, memo);

    std::cout << "Contraseña (DP): " << resultado << "\n";
    return 0;
}
