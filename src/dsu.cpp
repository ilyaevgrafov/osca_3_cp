#include "dsu.hpp"

#include <numeric>
#include <utility>

DSU::DSU(int n) : parent(n), size(n, 1), components(n) {
    std::iota(parent.begin(), parent.end(), 0);
}

int DSU::find(int v) {
    if (parent[v] != v) {
        parent[v] = find(parent[v]);
    }
    return parent[v];
}

void DSU::unite(int a, int b) {
    a = find(a);
    b = find(b);

    if (a == b) {
        return;
    }

    if (size[a] < size[b]) {
        std::swap(a, b);
    }
    parent[b] = a;
    size[a] += size[b];
    --components;
}

int DSU::component_count() const {
    return components;
}
