#include "barcode.h"

#include <algorithm>
#include <iostream>
#include <iterator>
#include <print>
#include <string>

int main()
{
    std::string barcode{std::istreambuf_iterator<char>(std::cin), {}};
    std::erase_if(barcode, ::isspace);
    const auto pattern_size = min_pattern_size(barcode);
    std::println("{}", pattern_size);

    return pattern_size > 0 ? 0 : 1;
}
