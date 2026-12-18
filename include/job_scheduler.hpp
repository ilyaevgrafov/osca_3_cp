#pragma once

#include "job_graph.hpp"

class JobScheduler {
public:
    explicit JobScheduler(int max_parallel);

    int get_max_parallel() const;
    void set_max_parallel(int max_parallel);
    void run(const JobGraph& graph) const;

private:
    int max_parallel;
};
