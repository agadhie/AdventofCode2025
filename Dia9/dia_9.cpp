#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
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
    std::string line;
    
    long long min_x = 2e18, max_x = -2e18;
    long long min_y = 2e18, max_y = -2e18;

    while (std::getline(std::cin, line)) {
        if (line.empty()) continue;
        for(char &c : line) if (c == ',') c = ' ';
        
        long long x, y;
        if (std::sscanf(line.c_str(), "%lld %lld", &x, &y) == 2) {
            ht.insert(x, y);
            if (x < min_x) min_x = x;
            if (x > max_x) max_x = x;
            if (y < min_y) min_y = y;
            if (y > max_y) max_y = y;
        }
    }

    long long max_area = 0;

 
    for (int i = 0; i < HASH_SIZE; ++i) {
        for (auto &node : ht.buckets[i]) {
      
            
            long long dist_x = std::max(std::abs(node.x - min_x), std::abs(node.x - max_x));
            long long height = node.y_max - node.y_min; // Altura interna de esta columna
            
         
            long long area_ancho = dist_x * (node.y_max - node.y_min);
            
            long long area_alto1 = std::abs(node.x - min_x) * std::max(std::abs(node.y_max - min_y), std::abs(node.y_min - max_y));
            long long area_alto2 = std::abs(node.x - max_x) * std::max(std::abs(node.y_max - min_y), std::abs(node.y_min - max_y));

            max_area = std::max({max_area, area_ancho, area_alto1, area_alto2});
        }
    }

    std::cout << "Resultado final: " << max_area << std::endl;
    return 0;
}
