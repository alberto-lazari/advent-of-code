#pragma once

#include <iostream>
#include <map>
#include <print>
#include <unordered_map>

inline constexpr std::multimap<unsigned, int> compute_sorted_occurrences()
{
    // Read all numbers and insert them in a hash map, counting occurrences: O ( ~N )

    std::unordered_map<int, unsigned> n_occurrences;
    // O ( N )
    for (int n; std::cin >> n;) {
        // O ( ~1 )
        const auto it = n_occurrences.find(n);

        if (it != n_occurrences.end()) {
            ++it->second;
        }
        else {
            // O ( ~1 )
            n_occurrences.emplace(n, 1);
        }
    }

    // Reverse the previous map in a second one, sorted by occurrences.
    // Can't really do better than O ( N * log N ), since a sorting has to be done somewhere

    std::multimap<unsigned, int> occurrences_of_n;
    // O ( N )
    for (const auto& [n, occurrences] : n_occurrences) {
        // O ( log N )
        occurrences_of_n.emplace(occurrences, n);
        // println(stderr, "{}, {}", n, occurrences);
    }

    return occurrences_of_n;
}
