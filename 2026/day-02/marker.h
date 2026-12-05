#pragma once

#include <algorithm>
#include <cstddef>
#include <utility>

template <typename Pattern>
class Marker {
    using Waypoint = Pattern::const_iterator;
    using Color = Pattern::value_type;

private:
    const Pattern moving_pattern;
    Waypoint current_waypoint;
    std::size_t total_distance = 0;

public:
    constexpr explicit Marker(Pattern&& imoving_pattern)
        : moving_pattern(std::forward<Pattern>(imoving_pattern))
        , current_waypoint(moving_pattern.cbegin())
    {}

    constexpr std::size_t traveled_distance() const noexcept { return total_distance; }

    constexpr void travel_to(const Color& color)
    {
        // O ( moving_pattern.size() )
        // Still pretty fast since the moving pattern is 6 characters, basically constant time
        const auto next_waypoint = std::find(moving_pattern.cbegin(), moving_pattern.cend(), color);
        if (next_waypoint == moving_pattern.end()) {
            // Don't move if color is not in the pattern
            return;
        }

        // -3 -2 -1 0 1 2
        //        ^
        const auto waypoint_distance = next_waypoint - (current_waypoint + 1);
        // 3 4 5 0 1 2
        //     ^
        const auto circular_waypoint_distance = (waypoint_distance + moving_pattern.size()) % moving_pattern.size();
        total_distance += circular_waypoint_distance + 1;

        current_waypoint = next_waypoint;
    }
};
