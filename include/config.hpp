#pragma once

#include "job.hpp"
#include <string>
#include <vector>

namespace config {

struct JobConfig {
    Job job;
    std::vector<std::string> dependencies;
};

std::vector<JobConfig> parse_ini(const std::string& filename);

}
