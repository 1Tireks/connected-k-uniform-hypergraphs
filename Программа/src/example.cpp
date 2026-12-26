#include "hypergraph.hpp"

#include <exception>
#include <iostream>
#include <vector>

namespace {

void print_degrees(const Hypergraph& h) {
    auto d = h.degree_vector();
    std::cout << "степени: ";
    for (int x : d) {
        std::cout << x << " ";
    }
    std::cout << "\n";
}

}  // namespace

int main() {
    try {
        std::cout << "=== Ручной пример 3-однородного гиперграфа ===\n";
        Hypergraph h(6);
        h.add_edge({0, 1, 2});
        h.add_edge({2, 3, 4});
        h.add_edge({4, 5, 0});

        std::cout << h.to_string();
        std::cout << "3-однородный: " << (h.is_k_uniform(3) ? "да" : "нет") << "\n";
        print_degrees(h);
    } catch (const std::exception& e) {
        std::cerr << "ошибка: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
