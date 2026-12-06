#pragma once

#include <algorithm>
#include <iostream>
#include <print>
#include <string>
#include <string_view>

constexpr bool scan(const std::string_view barcode, const std::string_view pattern) {
    if (pattern.size() > barcode.size()) {
        return false;
    }

    for (std::size_t idx = 0; idx < barcode.size(); ++idx) {
        const auto b = barcode[idx];
        const auto p = pattern[idx % pattern.size()];
        if (b == '?' || p == '?') { 
            continue;
        } else if (b != p) {
            return false;
        }
    }
    return true;
}

constexpr std::string reprint(const std::string_view barcode, const std::size_t pattern_size)
{
    if (pattern_size > barcode.size()) {
        return "";
    }

    std::string pattern{barcode.substr(0, pattern_size)};
    for (std::size_t idx = 0; idx < pattern.size(); ++idx) {
        auto& color = pattern[idx];
        for (std::size_t rep = 0; idx + (pattern.size() * rep) < barcode.size(); ++rep) {
            const auto c = barcode[idx + (pattern.size() * rep)];
            if (c == '?') {
                // Anything is ok in this position
                continue;
            } else if (color == '?') {
                // The new color has to appear in this position on next repetitions
                color = c;
            } else if (c != color) {
                // Pattern cannot be valid with this size
                return pattern;
            }
        }
    }
    return pattern;
}

constexpr std::size_t min_pattern_size(const std::string_view barcode)
{
    std::string pattern;
    for (std::size_t length = 1; length <= barcode.size(); ++length) {
        pattern = reprint(barcode, length);
        if (scan(barcode, pattern)) {
            return pattern.size();
        }
    }

    std::println(stderr, "{} -> {}", barcode, pattern);
    return 0;
}
