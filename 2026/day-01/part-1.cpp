#include "occurrences.h"

#include <iostream>
#include <print>

int solution()
{
    // Should be a decent O ( N * log N )
    const auto occurrences_of_n = compute_sorted_occurrences();

    constexpr unsigned elements_num = 3;
    if (occurrences_of_n.size() < elements_num) {
        return -1;
    }

    int result = 1;
    auto it = occurrences_of_n.crbegin();
    for (unsigned i = 0; i < elements_num; ++i, ++it) {
        result *= it->second;
        // println(std::cerr, "{}, {}", it->first, it->second);
    }

    return result;
}

int main()
{
    std::println("{}", solution());

    return 0;
}
