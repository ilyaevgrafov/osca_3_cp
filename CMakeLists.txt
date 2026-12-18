cmake_minimum_required(VERSION 3.16)
project(job_scheduler LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(scheduler_core STATIC
    src/config.cpp
    src/dsu.cpp
    src/job_graph.cpp
    src/kahn_state.cpp
    src/process.cpp
    src/job_scheduler.cpp
)
target_include_directories(scheduler_core PUBLIC include)
target_compile_options(scheduler_core PRIVATE -Wall -Wextra -Wpedantic)

add_executable(job-scheduler
    src/main.cpp
    src/cli.cpp
)
target_link_libraries(job-scheduler PRIVATE scheduler_core)
target_compile_options(job-scheduler PRIVATE -Wall -Wextra -Wpedantic)
