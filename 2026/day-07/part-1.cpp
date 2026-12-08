#include <iostream>
#include <optional>
#include <print>
#include <sstream>
#include <stack>
#include <string>
#include <string_view>
#include <unordered_map>
#include <variant>
#include <vector>

struct Vec2 {
    int x, y;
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

auto find_location(const Instruction::Type& instruction, std::unordered_map<std::string_view, Vec2>& locations)
{
    return match(instruction,
        [](const Instruction::At& at) -> std::optional<Vec2> { return at.location; },
        [&](const Instruction::From& from) -> std::optional<Vec2> {
            const auto other_it = locations.find(from.point);
            if (other_it == locations.end()) {
                return std::nullopt;
            }
            const auto& other = other_it->second;
            const auto [x, y] = from.distance;
            return Vec2{ other.x + x, other.y + y };
        },
        [&](const Instruction::Between& between) -> std::optional<Vec2> {
            const auto a_it = locations.find(between.A);
            const auto b_it = locations.find(between.B);
            if (a_it == locations.end() || b_it == locations.end()) {
                return std::nullopt;
            }
            const auto& A = a_it->second;
            const auto& B = b_it->second;
            return Vec2{ (A.x + B.x) / 2, (A.y + B.y) / 2 };
        },
        [](const auto&) -> std::optional<Vec2> { return std::nullopt; }
    );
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

int main()
{
    std::unordered_map<std::string, Instruction::Type> manual;
    for (std::string line; std::getline(std::cin, line);) {
        const auto [point, instruction] = parse(line);
        manual.emplace(std::move(point), std::move(instruction));
    }

    // for (const auto& [point, instruction] : manual) {
    //     std::print(stderr, "{}\t", point);
    //     print(instruction);
    // }

    constexpr std::string_view treasure = "SHOVEL";
    std::stack<std::pair<std::string_view, Instruction::Type*>> instructions;
    instructions.push({ treasure, &manual[treasure.data()] });

    std::unordered_map<std::string_view, Vec2> locations;
    while (!instructions.empty()) {
        const auto& [point, instruction] = instructions.top();
        // std::print(stderr, "{}\t", point);
        // print(*instruction);
        const auto location = find_location(*instruction, locations);
        if (!location) {
            // Location could not be found due to missing dependencies.
            // Find those now, with a higher priority
            const auto dependencies = match(*instruction,
                [](const Instruction::From& from) -> std::vector<std::string_view> { return { from.point }; },
                [](const Instruction::Between& between) -> std::vector<std::string_view> { return { between.A, between.B }; },
                [](const auto&) -> std::vector<std::string_view> { return {}; }
            );
            for (const auto& dep : dependencies) {
                instructions.push({ dep, &manual[dep.data()] });
            }
            continue;
        }
        // std::println(stderr, "-> ({}, {})", location->x, location->y);
        locations.emplace(point, *location);
        instructions.pop();
    }

    const auto& [x, y] = locations[treasure.data()];
    std::println("{},{}", x, y);

    return 0;
}
