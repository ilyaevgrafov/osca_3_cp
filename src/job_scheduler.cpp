#include "job_scheduler.hpp"

#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include <algorithm>
#include <cerrno>
#include <cstddef>
#include <cstdio>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <unordered_map>
#include <utility>

#include "job.hpp"
#include "job_graph.hpp"
#include "kahn_state.hpp"
#include "process.hpp"

JobScheduler::JobScheduler(int max_parallel) {
    set_max_parallel(max_parallel);
}

int JobScheduler::get_max_parallel() const {
    return max_parallel;
}

void JobScheduler::set_max_parallel(int max_parallel) {
    if (max_parallel <= 0) {
        throw std::invalid_argument("Invalid parallelism limit");
    }
    this->max_parallel = max_parallel;
}

void JobScheduler::run(const JobGraph& graph) const {
    std::cerr << "Scheduler PID: " << getpid() << '\n';
    std::cerr << "Jobs: " << graph.size() << '\n';
    std::cerr << "Max parallel: " << max_parallel << '\n';

    KahnState state(graph.adjacency(), graph.indegrees());

    const int limit = std::min(max_parallel, graph.size());
    std::unordered_map<pid_t, int> running;
    running.reserve(limit);

    try {
        while (!state.finished()) {
            while (state.has_ready() && running.size() < static_cast<std::size_t>(limit)) {
                const int id = state.next_vertex();
                const Job& job = graph.job(id);

                running.emplace(0, id);
                auto entry = running.extract(0);
                const pid_t pid = process::launch_process_group(job.program, job.args);
                entry.key() = pid;
                running.insert(std::move(entry));

                std::cerr << "Started " << job.name << " (PID: " << pid << ")\n";
            }

            int status;
            const pid_t pid = process::wait_child(-1, status);
            const auto it = running.find(pid);
            if (it == running.end()) {
                throw std::runtime_error("Unexpected child process");
            }
            const int id = it->second;
            running.erase(it);

            if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
                std::cerr << "Failed " << graph.job(id).name << " (PID: " << pid << ")";
                if (WIFEXITED(status)) {
                    std::cerr << ", exit code: " << WEXITSTATUS(status);
                } else if (WIFSIGNALED(status)) {
                    std::cerr << ", signal: " << WTERMSIG(status);
                }
                std::cerr << '\n';

                if (kill(-pid, SIGKILL) == -1 && errno != ESRCH) {
                    std::perror("kill failed job group");
                }
                throw std::runtime_error("Job failed: " + graph.job(id).name);
            }
            std::cerr << "Finished " << graph.job(id).name << " (PID: " << pid << ")\n";
            state.complete_vertex(id);
        }
    } catch (...) {
        for (const auto& entry : running) {
            std::cerr << "Terminating " << graph.job(entry.second).name << " (PGID: " << entry.first << ")\n";
            if (kill(-entry.first, SIGKILL) == -1 && errno != ESRCH) {
                std::perror("kill group");
            }
        }
        for (const auto& entry : running) {
            int status;
            try {
                process::wait_child(entry.first, status);
            } catch (const std::exception& error) {
                std::fprintf(stderr, "%s\n", error.what());
            }
        }
        throw;
    }

    std::cerr << "All jobs completed successfully\n";
}
