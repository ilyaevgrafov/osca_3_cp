#pragma once

#include <vector>

class DSU {
public:
    explicit DSU(int n);

    void unite(int a, int b);
    int component_count() const;

private:
    int find(int v);

    std::vector<int> parent;
    std::vector<int> size;
    int components;
};
