#include <algorithm>
#include <iostream>
#include <optional>
#include <print>
#include <ranges>
#include <span>
#include <sstream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <variant>
#include <vector>

struct Vec2 {
    int x, y;
    constexpr Vec2 operator+(const Vec2& other) const { return { x + other.x, y + other.y }; }
    constexpr Vec2 operator-(const Vec2& other) const { return { x - other.x, y - other.y }; }
    constexpr Vec2 operator/(const int k) const { return { x / k, y / k }; }
    constexpr Vec2 operator*(const int k) const { return { x * k, y * k }; }
};

template <typename... Ts> struct Cases : Ts... { using Ts::operator()...; };
template <typename V, typename... Ts> constexpr decltype(auto) match(V&& value, Ts&&... cases)
{
    return std::visit(Cases<Ts...>{ std::forward<Ts>(cases)... }, std::forward<V>(value));
}

namespace Instruction {
    struct At { Vec2 location; };
    struct From { std::string point; Vec2 distance; };
    struct Between { std::string A, B; };
    using Type = std::variant<std::monostate, At, From, Between>;
}

std::pair<std::string, Instruction::Type> parse(const std::string& line)
{
    std::istringstream ss{line};
    std::string word;
    char comma;

    std::string point;
    ss >> point >> word;
    auto is = [&](const char* s) { return std::strstr(line.data() + ss.tellg(), s) != nullptr; };
    if (is("at")) {
        ss >> word;
        int x, y;
        ss >> x >> comma >> y;
        return { point, { Instruction::At{ {x, y} } } };
    } else if (is("from")) {
        int x, y;
        std::string other;
        ss >> x >> comma >> y >> word >> other;
        return { point, { Instruction::From{ std::move(other), {x, y} } } };
    } else if (is("between")) {
        std::string A, B;
        ss >> word >> A >> word >> B;
        return { point, { Instruction::Between{ std::move(A), std::move(B) } } };
    }
    return { point, std::monostate{} };
}

void print(const Instruction::Type& instruction)
{
    match(instruction,
        [](const Instruction::At& at) {
            const auto [x, y] = at.location;
            std::println(stderr, "At\t({}, {})", x, y);
        },
        [](const Instruction::From& from) {
            const auto [x, y] = from.distance;
            std::println(stderr, "From\t{} ({}, {})", from.point, x, y);
        },
        [](const Instruction::Between& between) {
            std::println(stderr, "Between\t{} {}", between.A, between.B);
        },
        [](const auto&) { std::println(stderr, "Unknown"); }
    );
}

template <typename T>
class Mat2 {
private:
    std::size_t rowsn, colsn;
    std::vector<T> data;

public:
    Mat2(const std::size_t irowsn, const std::size_t icolsn)
        : rowsn(irowsn)
        , colsn(icolsn)
        , data(rowsn * colsn, {})
    {
    }

    constexpr std::size_t rows_number() const noexcept { return rowsn; }
    constexpr std::size_t cols_number() const noexcept { return colsn; }

    T& operator[](this auto& self, const std::size_t r, const std::size_t c)
    {
        return self.data[r * self.colsn + c];
    }

    auto row(this auto& self, const std::size_t r)
    {
        return std::span{self.data}.subspan(r * self.colsn, self.colsn);
    }
};

// Solve a linear system in the form C X = B, where:
// - C is this matrix, representing the coefficients the variables in X
// - B is the constants vector
// @return X, where missing rows are free variables of the system
template <typename Cv, typename Bv>
std::vector<std::optional<Bv>> solve(Mat2<Cv>& C, std::vector<Bv>& B)
{
    const auto rows = C.rows_number();
    const auto cols = C.cols_number();
    std::vector<std::optional<typename std::remove_reference_t<decltype(B)>::value_type>> X(cols);

    // Gauss helpers
    auto non_zero_row = [&](std::size_t begin, std::size_t end, std::size_t col) {
        return std::views::iota(begin, end)
            | std::views::filter([&, col](auto r) {
                return C[r, col] != 0;
            });
    };
    auto swap = [&](std::size_t row1, std::size_t row2)
    {
        std::ranges::swap_ranges(C.row(row1), C.row(row2));
        std::swap(B[row1], B[row2]);
    };
    auto eliminate = [&](std::size_t pivot_row, std::size_t target_row, std::size_t col)
    {
        const auto pivot = C[pivot_row, col];
        const auto target = C[target_row, col];
        const bool greater_target = std::abs(pivot) <= std::abs(target);
        const auto k = greater_target ? -target / pivot : -pivot / target;

        for (auto [p, t] : std::views::zip(C.row(pivot_row), C.row(target_row))) {
            t += greater_target ? p * k : p / k;
        }
        B[target_row] = B[target_row]
            + (greater_target ? B[pivot_row] * k : B[pivot_row] / k);
    };

    // Gauss-eliminate this matrix
    std::unordered_map<std::size_t /*col*/, std::size_t /*pivot_row*/> pivot_rows;
    for (auto col : std::views::indices(cols)) {
        const auto pivot_row = pivot_rows.size();
        if (pivot_row == rows) {
            break;
        }

        // Find non-zero value to place on pivot
        auto non_zero = non_zero_row(pivot_row, rows, col);
        const auto n = std::ranges::min_element(non_zero, {},
            [&](auto r) { return std::abs(C[r, col]); });
        if (n == non_zero.end()) {
            // Free variable
            continue;
        }
        if (*n != pivot_row) {
            swap(pivot_row, *n);
        }
        pivot_rows.emplace(col, pivot_row);

        // Eliminate all non-zero values left below the pivot
        for (const auto r : non_zero_row(pivot_row + 1, rows, col)) {
            eliminate(pivot_row, r, col);
        }
    }

    // Eliminate above pivot too, like in Gauss-Jordan
    for (const auto col : std::views::indices(cols) | std::views::reverse) {
        if (!pivot_rows.contains(col)) {
            // Free variable
            continue;
        }
        const auto pivot_row = pivot_rows[col];
        for (const auto r : non_zero_row(0, pivot_row, col)) {
            eliminate(pivot_row, r, col);
        };

        for (const auto c : std::views::iota(col, cols)) {
            if (!pivot_rows.contains(c) && C[pivot_row, c] != 0) {
                // Column depends from a free variable
                continue;
            }
        }
        X[col] = B[pivot_row] / C[pivot_row, col];
    }

    return X;
}

int main()
{
    std::unordered_multimap<std::string, std::unique_ptr<Instruction::Type>> manual;
    std::unordered_map<std::string, std::size_t> point_index;

    // Parse instructions
    for (std::string line; std::getline(std::cin, line);) {
        const auto [point, instruction] = parse(line);
        point_index.emplace(point, point_index.size());
        match(instruction,
            [&](const Instruction::From& from) {
                point_index.emplace(from.point, point_index.size());
            },
            [&](const Instruction::Between& between) {
                point_index.emplace(between.A, point_index.size());
                point_index.emplace(between.B, point_index.size());
            },
            [&](const auto&) {}
        );
        manual.emplace(
            std::move(point),
            std::make_unique<Instruction::Type>(std::move(instruction))
        );
    }

    // Translate instructions into linear equations
    Mat2<int> coefficients(manual.size(), point_index.size());
    std::vector<Vec2> constants(manual.size());
    std::size_t instruction_idx = 0;
    for (const auto& [point, instruction] : manual) {
        const auto point_idx = point_index[point];
        match(*instruction,
            [&](const Instruction::At& at) {
                // Constant: point is exactly at that location
                coefficients[instruction_idx, point_idx] = 1;
                constants[instruction_idx] = at.location;
            },
            [&](const Instruction::From& from) {
                const auto other_idx = point_index[from.point];
                //     point = from.point + distance
                // ==> point - from.point = distance
                coefficients[instruction_idx, point_idx] = 1;
                coefficients[instruction_idx, other_idx] = -1;
                constants[instruction_idx] = from.distance;
            },
            [&](const Instruction::Between& between) {
                const auto A = point_index[between.A];
                const auto B = point_index[between.B];
                //     point = (A + B) / 2
                // ==> 2 * point = A + B
                // ==> 2 * point - A - B = 0
                coefficients[instruction_idx, point_idx] = 2;
                coefficients[instruction_idx, A] = -1;
                coefficients[instruction_idx, B] = -1;
                constants[instruction_idx] = {0, 0};
            },
            [&](const auto&) {}
        );
        ++instruction_idx;
    }

    constexpr std::string_view treasure = "X";
    const auto points = solve(coefficients, constants);

    // std::vector<std::string_view> point_names(point_index.size());
    // for (const auto& [point, index] : point_index) point_names[index] = point;

    // for (const auto idx : std::views::indices(points.size())) {
    //     if (const auto location = points[idx]) {
    //         std::println(stderr, "{} -> {}, {}", point_names[idx], location->x, location->y);
    //     } else {
    //         std::println(stderr, "{} free", point_names[idx]);
    //     }
    // }

    // for (const auto& point : point_names) std::print(stderr, "{}\t", point);
    // std::println(stderr, "");
    // instruction_idx = 0;
    // for (const auto& [_, instruction] : manual) {
    //     // print(*instruction);
    //     for (const auto& val : coefficients.row(instruction_idx)) {
    //         std::print(stderr, "{}\t", val);
    //     }
    //     const auto [x, y] = constants[instruction_idx];
    //     std::println(stderr, "({}, {})", x, y);
    //     ++instruction_idx;
    // }

    const auto treasure_point = points[point_index[std::string{treasure}]];
    const auto& [x, y] = treasure_point ? *treasure_point : Vec2{0, 0};
    std::println("{},{}", x, y);
    return treasure_point ? 0 : 1;
}
