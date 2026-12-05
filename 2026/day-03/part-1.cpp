#include "trees_map.h"

#include <iostream>
#include <iterator>
#include <print>
#include <string>

int main()
{
    // Read whole stdin into the string
    const std::string grid{std::istreambuf_iterator<char>(std::cin), {}};
    const TreesMap trees_map{grid};

    if (trees_map.rows() <= 0 || trees_map.columns() <= 0) {
        return 1;
    }

    unsigned trees = 0;

    // Iterate all squares having a top edge like this:
    // x_left   x_right
    // #........#  y_top
    // ..........  y_top + 1
    //
    // The edge length determines the overall size of the square.
    // With this it is sufficient to verify that the bottom edge is valid as well.
    //
    // ..........  y_bottom - 1
    // #........#  y_bottom = y_top + square_size
    for (std::size_t y_top = 0; y_top < trees_map.rows() - 1; ++y_top) {
        const auto row_top = trees_map.row(y_top);

        for (std::size_t x_left = 0; x_left < trees_map.columns() - 1; ++x_left)  {
            if (!row_top[x_left]) {
                continue;
            }

            for (std::size_t x_right = x_left + 1; x_right < trees_map.columns(); ++x_right) {
                if (!row_top[x_right]) {
                    continue;
                }

                const auto square_size = x_right - x_left;
                const auto row_bottom_index = y_top + square_size;
                if (row_bottom_index >= trees_map.rows()) {
                    // Squares will only grow bigger on greater x_right
                    break;
                }

                const auto row_bottom = trees_map.row(row_bottom_index);
                if (row_bottom[x_left] && row_bottom[x_right]) {
                    ++trees;
                }
            }
        }
    }

    std::println("{}", trees);

    return 0;
}
