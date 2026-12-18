#include "process.hpp"

#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include <cerrno>
#include <cstdio>
#include <stdexcept>
#include <string>
#include <system_error>
#include <vector>

namespace process {

pid_t launch_process_group(const std::string& program,
                           const std::vector<std::string>& args) {
    std::vector<char*> argv;
    argv.reserve(args.size() + 2);
    argv.push_back(const_cast<char*>(program.c_str()));
    for (const auto& arg : args) {
        argv.push_back(const_cast<char*>(arg.c_str()));
    }
    argv.push_back(nullptr);

    const pid_t pgid = fork();
    if (pgid == -1) {
        throw std::system_error(errno, std::generic_category(), "fork");
    }
    if (pgid == 0) {
        if (setpgid(0, 0) == -1) {
            _exit(126);
        }
        execvp(program.c_str(), argv.data());
        _exit(127);
    }

    if (setpgid(pgid, pgid) == -1) {
        const int error = errno;
        if (error != EACCES) {
            if (kill(-pgid, SIGKILL) == -1 && errno != ESRCH) {
                std::perror("kill group");
            }
            if (kill(pgid, SIGKILL) == -1 && errno != ESRCH) {
                std::perror("kill child");
            }
            int status;
            pid_t result;
            do {
                result = waitpid(pgid, &status, 0);
            } while (result == -1 && errno == EINTR);
            if (result == -1) {
                std::perror("waitpid");
            }
            throw std::system_error(error, std::generic_category(), "setpgid");
        }
    }
    return pgid;
}

pid_t wait_child(pid_t pid, int& status) {
    if (pid != -1 && pid <= 0) {
        throw std::invalid_argument("Invalid child PID");
    }

    pid_t result;
    do {
        result = waitpid(pid, &status, 0);
    } while (result == -1 && errno == EINTR);

    if (result == -1) {
        throw std::system_error(errno, std::generic_category(), "waitpid");
    }
    return result;
}

}
