#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <cstdio>

const int HASH_SIZE = 10007;

struct Node {
    long long x;
    long long y_min;
    long long y_max;
};

struct ManualHashTable {
    std::vector<Node> buckets[HASH_SIZE];

    int hash_function(long long x) {
        return std::abs(x) % HASH_SIZE;
    }

    void insert(long long x, long long y) {
        int index = hash_function(x);
        for (auto &node : buckets[index]) {
            if (node.x == x) {
                if (y < node.y_min) node.y_min = y;
                if (y > node.y_max) node.y_max = y;
                return;
            }
        }
        buckets[index].push_back({x, y, y});
    }
};

int main() {
    ManualHashTable ht;
    std::ifstream archivo("input1.txt"); 

    if (!archivo.is_open()) {
        std::cerr << "Error: No se pudo abrir input.txt" << std::endl;
        return 1;
    }

    std::string linea;
    long long global_min_x = 2e18, global_max_x = -2e18;

    while (std::getline(archivo, linea)) {
        if (linea.empty()) continue;

        for (char &c : linea) {
            if (c == ',' || c == ';' || c == ':') c = ' ';
        }

        long long x, y;
        if (std::sscanf(linea.c_str(), "%lld %lld", &x, &y) == 2) {
            ht.insert(x, y);
            if (x < global_min_x) global_min_x = x;
            if (x > global_max_x) global_max_x = x;
        }
    }
    archivo.close();

    std::vector<Node*> all_nodes;
    for (int i = 0; i < HASH_SIZE; ++i) {
        for (size_t j = 0; j < ht.buckets[i].size(); ++j) {
            all_nodes.push_back(&ht.buckets[i][j]);
        }
    }

    long long max_area = 0;
    for (size_t i = 0; i < all_nodes.size(); ++i) {
        for (size_t j = i + 1; j < all_nodes.size(); ++j) {
            long long width = std::abs(all_nodes[i]->x - all_nodes[j]->x);
            
            long long h1 = std::abs(all_nodes[i]->y_max - all_nodes[j]->y_min);
            long long h2 = std::abs(all_nodes[i]->y_min - all_nodes[j]->y_max);
            
            long long area = width * std::max(h1, h2);
            if (area > max_area) max_area = area;
        }
    }

    std::cout << "Resultado final: " << max_area << std::endl;

    return 0;
}
