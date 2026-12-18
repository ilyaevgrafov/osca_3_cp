#include "config.hpp"

#include <cstddef>
#include <fstream>
#include <istream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace config {
namespace {

std::string trim(const std::string& text) {
    const auto first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return {};
    }
    const auto last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

void fail(std::size_t line, const std::string& message) {
    throw std::runtime_error("INI line " + std::to_string(line) + ": " + message);
}

bool valid_name(const std::string& name) {
    return !name.empty() && name.find_first_of("[],") == std::string::npos;
}

std::vector<std::string> parse_dependencies(const std::string& value,
                                            std::size_t line) {
    std::vector<std::string> result;
    if (value.empty()) {
        return result;
    }

    std::size_t start = 0;
    while (true) {
        const auto comma = value.find(',', start);
        auto name = trim(value.substr(start, comma == std::string::npos
                                                ? comma : comma - start));
        if (!valid_name(name)) {
            fail(line, "invalid dependency name");
        }
        result.push_back(std::move(name));
        if (comma == std::string::npos) {
            return result;
        }
        start = comma + 1;
    }
}

void check_program(const JobConfig& config, std::size_t section_line) {
    if (config.job.program.empty()) {
        fail(section_line, "missing program for job " + config.job.name);
    }
}

std::vector<JobConfig> parse_ini(std::istream& input) {
    std::vector<JobConfig> configs;
    std::string line;
    std::size_t line_number = 0;
    std::size_t section_line = 0;
    bool dependencies_seen = false;

    while (std::getline(input, line)) {
        ++line_number;
        if (line.find('\0') != std::string::npos) {
            fail(line_number, "NUL byte is not allowed");
        }
        line = trim(line);
        if (line.empty() || line.front() == ';') {
            continue;
        }

        if (line.front() == '[') {
            if (line.back() != ']') {
                fail(line_number, "invalid section");
            }
            auto name = trim(line.substr(1, line.size() - 2));
            if (!valid_name(name)) {
                fail(line_number, "invalid job name");
            }
            if (!configs.empty()) {
                check_program(configs.back(), section_line);
            }

            configs.emplace_back();
            configs.back().job.name = std::move(name);
            section_line = line_number;
            dependencies_seen = false;
            continue;
        }

        if (configs.empty()) {
            fail(line_number, "key outside a job section");
        }

        const auto equals = line.find('=');
        if (equals == std::string::npos) {
            fail(line_number, "expected key = value");
        }
        const auto key = trim(line.substr(0, equals));
        auto value = trim(line.substr(equals + 1));
        auto& config = configs.back();

        if (key == "program") {
            if (!config.job.program.empty()) {
                fail(line_number, "duplicate program");
            }
            if (value.empty()) {
                fail(line_number, "empty program");
            }
            config.job.program = std::move(value);
        } else if (key == "arg") {
            config.job.args.push_back(std::move(value));
        } else if (key == "depends_on") {
            if (dependencies_seen) {
                fail(line_number, "duplicate depends_on");
            }
            config.dependencies = parse_dependencies(value, line_number);
            dependencies_seen = true;
        } else {
            fail(line_number, "unknown key: " + key);
        }
    }

    if (input.bad() || !input.eof()) {
        throw std::runtime_error("INI read error");
    }
    if (!configs.empty()) {
        check_program(configs.back(), section_line);
    }

    return configs;
}

}

std::vector<JobConfig> parse_ini(const std::string& filename) {
    std::ifstream input(filename);
    if (!input) {
        throw std::runtime_error("cannot open INI: " + filename);
    }
    return parse_ini(input);
}

}
