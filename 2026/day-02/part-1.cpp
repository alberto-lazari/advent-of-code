#include <iostream>
#include <print>
#include <string_view>

template <typename iterator>
class circulator
{
private:
    iterator it, begin, end;
    unsigned increments = 0;

public:
    circulator(iterator&& ibegin, iterator&& iend)
        : it(ibegin)
        , begin(ibegin)
        , end(iend)
    {
    }

    unsigned distance_traveled() const
    {
        return increments;
    }

    auto operator*() const
    {
        return *it;
    }

    auto operator++()
    {
        // Trace the covered distance
        ++increments;
        ++it;
        if (it == end) {
            // Loop back to begin on end
            it = begin;
        }
        return it;
    }
};

int main()
{
    constexpr std::string_view moving_pattern = "roygbv";

    auto marker = circulator(moving_pattern.cbegin(), moving_pattern.cend());
    for (char c; std::cin >> c;) {
        // Go to next waypoint, check if that's the right color. If not, go to the next and repeat
        for (++marker; *marker != c; ++marker) {}
    }

    std::println("{}", marker.distance_traveled());

    return 0;
}
