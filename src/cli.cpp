#include "cli.hpp"

#include <charconv>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>

#include "config.hpp"
#include "job_graph.hpp"
#include "job_scheduler.hpp"

Cli::Cli(int argc, char* argv[]) {
    if (argc == 2 && std::string_view(argv[1]) == "--help") {
        help = true;
        return;
    }

    if (argc != 2 && argc != 4) {
        throw std::invalid_argument("Usage: job-scheduler <file.ini> [--max-parallel N]");
    }

    filename = argv[1];
    if (filename.empty() || filename.front() == '-') {
        throw std::invalid_argument("Expected configuration file");
    }

    if (argc == 4) {
        if (std::string_view(argv[2]) != "--max-parallel") {
            throw std::invalid_argument("Unknown option: " + std::string(argv[2]));
        }

        const std::string_view value(argv[3]);
        const auto result = std::from_chars(value.data(), value.data() + value.size(), max_parallel);
        if (result.ec != std::errc{} || result.ptr != value.data() + value.size() || max_parallel <= 0) {
            throw std::invalid_argument("--max-parallel must be a positive integer");
        }
    }
}

void Cli::run() const {
    if (help) {
        std::cout << "Usage: job-scheduler <file.ini> [--max-parallel N]\n"
                  << "  --max-parallel N  maximum concurrent jobs (default: 1)\n"
                  << "  --help            show this help\n";
        return;
    }

    const JobGraph graph(config::parse_ini(filename));
    JobScheduler scheduler(max_parallel);
    scheduler.run(graph);
}
