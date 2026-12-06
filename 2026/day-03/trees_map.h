#pragma once

#include <algorithm>
#include <iostream>
#include <print>
#include <ranges>
#include <string_view>
#include <vector>

class TreesMap {
private:
    static constexpr char tree = '#';
    static constexpr char ground = '.';

    const std::size_t columns_number = 0;
    const std::size_t rows_number = 0;
    std::vector<bool> flattened_map;

public:
    constexpr TreesMap(const std::string_view grid)
        : columns_number(std::ranges::find(grid, '\n') - grid.cbegin())
        , rows_number((grid.size() - std::ranges::count_if(grid, ::isspace)) / columns_number)
    {
        flattened_map.reserve(rows_number * columns_number);
        for (const auto c : grid) {
            if (c == tree || c == ground) {
                flattened_map.push_back(c == tree);
            }
        }
    }

    constexpr std::size_t rows() const noexcept { return rows_number; }
    constexpr std::size_t columns() const noexcept { return columns_number; }

    bool is_tree(const int x, const int y) const noexcept {
        if (x < 0 || y < 0 || x >= columns_number || y >= rows_number) {
            return false;
        }
        return *(flattened_map.begin() + y * columns_number + x);
    }

    auto row(const std::size_t row_index) const noexcept
    {
        if (row_index >= rows_number) {
            return std::views::counted(flattened_map.end(), 0);
        }
        return std::views::counted(flattened_map.begin() + row_index * columns_number, columns_number);
    }

    void print() const noexcept
    {
        std::println(stderr, "Map: {} x {}", rows_number, columns_number);
        for (std::size_t row_index = 0; row_index < rows_number; ++row_index) {
            for (const auto is_tree : row(row_index)) {
                std::cerr << (is_tree ? tree : ground);
            }
            std::cerr << '\n';
        }
    }
};
