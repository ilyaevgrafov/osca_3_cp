#include <cstdint>
#include <iostream>

int main() {
    std::uint64_t value = 1;

    for (int i = 0; i < 500'000'000; ++i) {
        value = value * 3 + 1;
    }

    std::cout << value << '\n';
}
