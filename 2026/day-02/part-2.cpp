#include "marker.h"

#include <algorithm>
#include <iostream>
#include <print>
#include <string_view>

int main()
{
    constexpr const std::string_view moving_pattern = "roygbv";

    std::string program;
    std::cin >> program;

    // O ( N * log N )
    std::sort(program.begin(), program.end(),
        [&moving_pattern](const char a, const char b)
        {
            // Find iterator to the color in the pattern.
            // Exclude the first character (initial position) so that it returns end() in that case
            const auto apos = std::find(moving_pattern.cbegin() + 1, moving_pattern.cend(), a);
            const auto bpos = std::find(moving_pattern.cbegin() + 1, moving_pattern.cend(), b);

            // Sort characters that are further in the pattern first.
            // Since the first character will get end() it will be the first sorted
            return apos > bpos;
        });

    Marker marker{std::move(moving_pattern)};
    // O ( N )
    for (char color : program) {
        // O ( 6 )
        marker.travel_to(color);
    }

    std::println("{}", marker.traveled_distance());

    return 0;
}
