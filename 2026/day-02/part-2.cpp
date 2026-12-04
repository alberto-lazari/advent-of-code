#include <algorithm>
#include <iostream>
#include <print>
#include <string>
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

unsigned execute_longest(std::string&& program)
{
    constexpr std::string_view moving_pattern = "roygbv";

    std::sort(program.begin(), program.end(),
        [&moving_pattern](const char a, const char b)
        {
            // Find iterator to the character in the pattern.
            // Exclude the first character (initial position) so that it returns end() in that case
            const auto apos = std::find(moving_pattern.cbegin() + 1, moving_pattern.cend(), a);
            const auto bpos = std::find(moving_pattern.cbegin() + 1, moving_pattern.cend(), b);

            // Sort characters that are further in the pattern first.
            // Since the first character will get end() it will be the first sorted
            return apos > bpos;
        });
    // std::println("{}", program);

    auto marker = circulator(moving_pattern.cbegin(), moving_pattern.cend());
    for (char c : program) {
        // Go to next waypoint, check if that's the right color. If not, go to the next and repeat
        for (++marker; *marker != c; ++marker) {}
    }

    return marker.distance_traveled();
}

int main()
{
    std::string program;
    std::cin >> program;
    std::println("{}", execute_longest(std::move(program)));

    return 0;
}
