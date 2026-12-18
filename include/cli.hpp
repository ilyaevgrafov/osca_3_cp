#pragma once

#include <string>

class Cli {
public:
    Cli(int argc, char* argv[]);
    void run() const;

private:
    std::string filename;
    int max_parallel = 1;
    bool help = false;
};
