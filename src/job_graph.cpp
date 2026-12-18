#include "job_graph.hpp"

#include <climits>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "config.hpp"
#include "dsu.hpp"
#include "job.hpp"
#include "kahn_state.hpp"

JobGraph::JobGraph(std::vector<config::JobConfig> configs) {
    if (configs.empty()) {
        throw std::runtime_error("JobGraph is empty");
    }
    if (configs.size() > static_cast<std::size_t>(INT_MAX)) {
        throw std::runtime_error("Too many jobs");
    }

    const int n = static_cast<int>(configs.size());
    jobs.reserve(n);
    adjacency_list.resize(n);
    indegree_list.resize(n);
    std::unordered_map<std::string, int> name_to_id;

    for (int i = 0; i < n; ++i) {
        auto& job = configs[i].job;
        if (!name_to_id.emplace(job.name, i).second) {
            throw std::runtime_error("Duplicate job: " + job.name);
        }
        jobs.push_back(std::move(job));
    }

    DSU dsu(n);
    std::vector<int> seen(n, -1);

    for (int i = 0; i < n; ++i) {
        for (const auto& name : configs[i].dependencies) {
            const auto it = name_to_id.find(name);
            if (it == name_to_id.end()) {
                throw std::runtime_error("Unknown dependency: " + name);
            }
            const int predecessor = it->second;
            if (seen[predecessor] == i) {
                throw std::runtime_error("Duplicate dependency: " + name + " in job " + jobs[i].name);
            }

            seen[predecessor] = i;
            adjacency_list[predecessor].push_back(i);
            ++indegree_list[i];
            dsu.unite(predecessor, i);
        }
    }

    if (dsu.component_count() != 1) {
        throw std::runtime_error("JobGraph is disconnected");
    }

    KahnState state(adjacency_list, indegree_list);
    if (!state.finish()) {
        throw std::runtime_error("JobGraph contains a cycle");
    }
}

int JobGraph::size() const {
    return static_cast<int>(jobs.size());
}

const Job& JobGraph::job(int id) const {
    return jobs[id];
}

const std::vector<std::vector<int>>& JobGraph::adjacency() const {
    return adjacency_list;
}

const std::vector<int>& JobGraph::indegrees() const {
    return indegree_list;
}
