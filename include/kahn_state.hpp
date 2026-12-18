#pragma once

#include <queue>
#include <vector>

class KahnState {
public:
    KahnState(const std::vector<std::vector<int>>& adjacency,
              const std::vector<int>& indegrees);

    bool has_ready() const;
    int next_vertex();
    void complete_vertex(int id);
    bool finished() const;
    bool finish();

private:
    const std::vector<std::vector<int>>& adjacency;
    std::vector<int> remaining;
    std::queue<int> ready;
    int completed = 0;
};
