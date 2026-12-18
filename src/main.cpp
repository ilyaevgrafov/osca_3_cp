#include <cstdio>
#include <cstdlib>
#include <exception>
#include <iostream>

#include "cli.hpp"

int main(int argc, char* argv[]) {
    try {
        const Cli cli(argc, argv);
        cli.run();
        return EXIT_SUCCESS;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return EXIT_FAILURE;
    } catch (...) {
        std::fprintf(stderr, "Unknown error\n");
        return EXIT_FAILURE;
    }
}
