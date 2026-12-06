#include "trees_map.h"

#include <algorithm>
#include <iostream>
#include <iterator>
#include <print>
#include <string>

struct Vec2 {
    int x, y;
};

void print_square(const Vec2& A, const Vec2& B, const Vec2& C, const Vec2& D)
{
    const Vec2 vertices[] = { A, B, C, D };
    const auto max_x = std::ranges::max(vertices, {}, &Vec2::x).x;

    for (std::size_t x = 0; x <= max_x; ++x) {
        std::cerr << x;
    }
    std::cerr << '\n';

    for (std::size_t y = 0; y <= std::ranges::max(vertices, {}, &Vec2::y).y; ++y) {
        for (std::size_t x = 0; x <= max_x; ++x) {
            std::cerr << (
                x == A.x && y == A.y ? 'A' :
                x == B.x && y == B.y ? 'B' :
                x == C.x && y == C.y ? 'C' :
                x == D.x && y == D.y ? 'D' :
                '.'
            );
        }
        std::println(stderr, "  {}", y);
    }
    std::cerr << '\n';
}

int main()
{
    // Read whole stdin into the string
    const std::string grid{std::istreambuf_iterator<char>(std::cin), {}};
    const TreesMap trees_map{grid};

    if (trees_map.rows() <= 0 || trees_map.columns() <= 0) {
        return 1;
    }

    unsigned trees = 0;

    // Iterate all squares by starting from vertex A:
    // ...A.
    // D....
    // .....
    // ....B
    // .C...
    // Vertex B is always searched with both x and y >= than A's.
    // Then, given A and B, C and D are identified at constant time.
    for (Vec2 A{0, 0}; A.y < trees_map.rows() - 1; ++A.y) {
        for (A.x = 0; A.x < trees_map.columns() - 1; ++A.x)  {
            if (!trees_map.is_tree(A.x, A.y)) {
                continue;
            }

            for (Vec2 B = A; B.y < trees_map.rows(); ++B.y) {
                for (B.x = A.x + 1; B.x < trees_map.columns(); ++B.x)  {
                    if (!trees_map.is_tree(B.x, B.y)) {
                        continue;
                    }

                    const auto dx = B.x - A.x;
                    const auto dy = B.y - A.y;
                    const Vec2 C{B.x - dy, B.y + dx};
                    const Vec2 D{A.x - dy, A.y + dx};
                    if (!trees_map.is_tree(C.x, C.y)) {
                        continue;
                    }
                    if (!trees_map.is_tree(D.x, D.y)) {
                        continue;
                    }

                    // print_square(A, B, C, D);
                    ++trees;
                }
            }
        }
    }

    std::println("{}", trees);

    return 0;
}
