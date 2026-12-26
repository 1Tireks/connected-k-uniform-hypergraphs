#include "hypergraph.hpp"

#include <exception>
#include <iostream>
#include <string>
#include <vector>

namespace {

int g_failed = 0;
int g_passed = 0;

void check(bool cond, const std::string& name) {
    if (cond) {
        ++g_passed;
        std::cout << "[ok]   " << name << "\n";
    } else {
        ++g_failed;
        std::cout << "[fail] " << name << "\n";
    }
}

void test_manual_hypergraph() {
    Hypergraph h(6);
    check(h.add_edge({0, 1, 2}), "добавление первого гиперребра");
    check(h.add_edge({2, 3, 4}), "добавление второго гиперребра");
    check(h.add_edge({4, 5, 0}), "добавление третьего гиперребра");
    check(!h.add_edge({0, 1, 2}), "повтор гиперребра отклоняется");
    check(!h.add_edge({0, 1, 9}), "вершина вне диапазона отклоняется");
    check(!h.add_edge({}), "пустое гиперребро отклоняется");

    check(h.vertex_count() == 6, "число вершин");
    check(h.edge_count() == 3, "число гиперрёбер");
    check(h.is_k_uniform(3), "ручной пример 3-однородный");
    check(!h.is_k_uniform(2), "ручной пример не 2-однородный");

    auto d = h.degree_vector();
    check(d == std::vector<int>({2, 1, 2, 1, 2, 1}), "вектор степеней ручного примера");
}

void test_isolated_vertex() {
    Hypergraph h(5);
    h.add_edge({0, 1, 2});
    check(h.is_k_uniform(3), "пример с изолированной вершиной всё ещё 3-однородный");
    check(h.degree(3) == 0, "степень изолированной вершины равна 0");
}

}  // namespace

int main() {
    try {
        test_manual_hypergraph();
        test_isolated_vertex();
    } catch (const std::exception& e) {
        std::cerr << "неожиданное исключение: " << e.what() << "\n";
        return 1;
    }

    std::cout << "\nитог: " << g_passed << " прошло, " << g_failed << " упало\n";
    return g_failed == 0 ? 0 : 1;
}
