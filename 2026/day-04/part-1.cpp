#include "barcode.h"

#include <iostream>
#include <print>
#include <string>

int main()
{
    bool ok = true;

    std::size_t total = 0;
    for (std::string line; std::getline(std::cin, line);) {
        const auto pattern_size = min_pattern_size(line);
        ok &= pattern_size > 0;
        total += pattern_size;
    }

    std::println("{}", total);

    return ok ? 0 : 1;
}
