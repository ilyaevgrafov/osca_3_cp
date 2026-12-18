#pragma once

#include <vector>

#include "config.hpp"
#include "job.hpp"

class JobGraph {
public:
    explicit JobGraph(std::vector<config::JobConfig> configs);

    int size() const;
    const Job& job(int id) const;
    const std::vector<std::vector<int>>& adjacency() const;
    const std::vector<int>& indegrees() const;

private:
    std::vector<Job> jobs;
    std::vector<std::vector<int>> adjacency_list;
    std::vector<int> indegree_list;
};
