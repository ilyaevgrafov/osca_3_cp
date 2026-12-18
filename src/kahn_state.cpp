#include "kahn_state.hpp"

#include <vector>

KahnState::KahnState(const std::vector<std::vector<int>>& adjacency,
                     const std::vector<int>& indegrees)
    : adjacency(adjacency), remaining(indegrees) {
    for (int i = 0; i < static_cast<int>(remaining.size()); ++i) {
        if (remaining[i] == 0) {
            ready.push(i);
        }
    }
}

bool KahnState::has_ready() const {
    return !ready.empty();
}

int KahnState::next_vertex() {
    if (ready.empty()) {
        return -1;
    }
    const int id = ready.front();
    ready.pop();
    return id;
}

void KahnState::complete_vertex(int id) {
    for (int neighbor : adjacency[id]) {
        --remaining[neighbor];
        if (remaining[neighbor] == 0) {
            ready.push(neighbor);
        }
    }
    ++completed;
}

bool KahnState::finished() const {
    return completed == static_cast<int>(remaining.size());
}

bool KahnState::finish() {
    while (has_ready()) {
        const int id = next_vertex();
        complete_vertex(id);
    }
    return finished();
}
