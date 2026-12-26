#pragma once

#include <cstddef>
#include <string>
#include <vector>

// Представление гиперграфа: вершины 0 до n-1 и список гиперрёбер + список инцидентности
class Hypergraph {
private:
    int n_; // V
    std::vector<std::vector<int>> edges_; // E
    std::vector<std::vector<int>> incidence_; // I

public:
    explicit Hypergraph(int n);

    int vertex_count() const { return n_; }
    int edge_count() const { return static_cast<int>(edges_.size()); }

    // Добавляет гиперребро. Вершины внутри ребра сортируются, дубликаты вершин запрещены (пока что, нужно уточнить).
    bool add_edge(std::vector<int> edge);

    const std::vector<std::vector<int>>& edges() const { return edges_; }
    const std::vector<int>& incident_edges(int v) const { return incidence_[v]; }

    int degree(int v) const;
    std::vector<int> degree_vector() const;

    bool is_k_uniform(int k) const;

    std::string to_string() const;

    // TODO: BFS-наращивание
};
