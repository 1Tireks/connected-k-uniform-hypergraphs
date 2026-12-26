#include "hypergraph.hpp"

#include <algorithm>
#include <sstream>
#include <stdexcept>

Hypergraph::Hypergraph(int n) : n_(n), incidence_(n) {
    if (n <= 0) {
        throw std::invalid_argument("число вершин должно быть положительным");
    }
}

bool Hypergraph::add_edge(std::vector<int> edge) {
    if (edge.empty()) {
        return false;
    }

    std::sort(edge.begin(), edge.end());
    edge.erase(std::unique(edge.begin(), edge.end()), edge.end());

    for (int v : edge) {
        if (v < 0 || v >= n_) {
            return false;
        }
    }

    for (const auto& existing : edges_) {
        if (existing == edge) {
            return false;
        }
    }

    int id = static_cast<int>(edges_.size());
    for (int v : edge) {
        incidence_[v].push_back(id);
    }
    edges_.push_back(std::move(edge));
    return true;
}

int Hypergraph::degree(int v) const {
    return static_cast<int>(incidence_[v].size());
}

std::vector<int> Hypergraph::degree_vector() const {
    std::vector<int> d(n_);
    for (int v = 0; v < n_; ++v) {
        d[v] = degree(v);
    }
    return d;
}

bool Hypergraph::is_k_uniform(int k) const {
    if (edges_.empty()) {
        return false;
    }
    for (const auto& e : edges_) {
        if (static_cast<int>(e.size()) != k) {
            return false;
        }
    }
    return true;
}

std::string Hypergraph::to_string() const {
    std::ostringstream out;
    out << "H: n = " << n_ << ", m = " << edges_.size() << "\n";
    for (std::size_t i = 0; i < edges_.size(); ++i) {
        out << "  e" << i << " = {";
        for (std::size_t j = 0; j < edges_[i].size(); ++j) {
            if (j) {
                out << ", ";
            }
            out << edges_[i][j];
        }
        out << "}\n";
    }
    return out.str();
}

// TODO: BFS-наращивание
