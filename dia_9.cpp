#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>

int main() {
    // TABLA HASH: Agrupamos los puntos por su coordenada X
    // Clave: coordenada X
    // Valor: Lista de todas las Y que existen en esa X
    std::unordered_map<long long, std::vector<long long>> hash_table;
    
    std::string line;
    int total_points = 0;

    while (std::getline(std::cin, line)) {
        if (line.empty()) continue;
        for(char &c : line) if (c == ',') c = ' ';
        
        long long x, y;
        if (std::sscanf(line.c_str(), "%lld %lld", &x, &y) == 2) {
            hash_table[x].push_back(y);
            total_points++;
        }
    }

    std::cerr << "Puntos leídos: " << total_points << std::endl;
    std::cerr << "Columnas en la tabla hash: " << hash_table.size() << std::endl;

    long long max_area = 0;

    // Extraemos las claves (las X únicas) de la tabla hash
    std::vector<long long> keys;
    for (auto const& [x, y_list] : hash_table) {
        keys.push_back(x);
    }

    // Comparamos columnas (X1 y X2) sacadas de la tabla hash
    for (size_t i = 0; i < keys.size(); ++i) {
        for (size_t j = i + 1; j < keys.size(); ++j) {
            long long x1 = keys[i];
            long long x2 = keys[j];
            long long width = std::abs(x1 - x2);

            // Accedemos a las listas de Y en O(1) usando la tabla hash
            for (long long y1 : hash_table[x1]) {
                for (long long y2 : hash_table[x2]) {
                    long long area = width * std::abs(y1 - y2);
                    if (area > max_area) max_area = area;
                }
            }
        }
    }

    std::cout << "Resultado final: " << max_area << std::endl;
    return 0;
}
