#include "marker.h"

#include <iostream>
#include <print>
#include <string_view>

int main()
{
    using namespace std::literals;
    Marker marker{"roygbv"sv};
    // O ( N )
    for (char color; std::cin >> color;) {
        // O ( 6 )
        marker.travel_to(color);
    }

    std::println("{}", marker.traveled_distance());

    return 0;
}
