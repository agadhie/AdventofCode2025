#include <iostream>
#include <fstream>
#include <string>
#include <vector>
struct Move {
    char dir;
    int steps;
};
int solveRec(const std::vector<Move>& moves, int index, int pos) {
    // Caso base: no quedan movimientos
    if (index >= moves.size()) return 0;
    // Calculamos la nueva posición
    int steps = moves[index].steps % 100;
    int newPos;
    if (moves[index].dir == 'L')
        newPos = (pos - steps + 100) % 100;
    else
        newPos = (pos + steps) % 100;
    // Contamos si es 0
    int add = (newPos == 0) ? 1 : 0;
    // Siguiente movimiento
    return add + solveRec(moves, index + 1, newPos);
}

int main() {
    std::ifstream file("input.txt");
    if (!file.is_open()) {
        std::cerr << "No se pudo abrir input.txt\n";
        return 1;
    }

    std::vector<Move> moves;
    std::string line;

    // Leemos todas las instrucciones primero
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        moves.push_back({ line[0], std::stoi(line.substr(1)) });
    }
    // Pos inicial
    int startPos = 50;
    int result = solveRec(moves, 0, startPos); //Aquí habrá recursividad
    std::cout << "Contraseña (recursiva): " << result << "\n";
    return 0;
}
