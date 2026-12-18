#pragma once

#include <sys/types.h>

#include <string>
#include <vector>

namespace process {

pid_t launch_process_group(const std::string& program,
                           const std::vector<std::string>& args);
pid_t wait_child(pid_t pid, int& status);

}
