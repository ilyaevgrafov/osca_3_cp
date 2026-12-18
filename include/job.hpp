#pragma once

#include <string>
#include <vector>

struct Job {
    std::string name;
    std::string program;
    std::vector<std::string> args;
};
