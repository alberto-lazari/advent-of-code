#include <algorithm>
#include <iostream>
#include <print>
#include <queue>
#include <string>
#include <vector>
#include <unordered_map>

struct Light {
    std::vector<Light*> connections;
    unsigned vertex_distance = std::numeric_limits<unsigned>::max();

    bool is_vertex() const { return connections.size() == 2; }
};

using Grid = std::unordered_map<unsigned, std::unique_ptr<Light>>;

Grid parse_input()
{
    Grid grid;
    for (unsigned id; std::cin >> id;) {
        auto [it, _] = grid.emplace(id, std::make_unique<Light>());
        const auto light = it->second.get();

        for (char sep = std::cin.get(); sep != '\n'; std::cin.get(sep)) {
            std::cin >> id;
            auto [it, _] = grid.emplace(id, std::make_unique<Light>());
            const auto connection = it->second.get();

            light->connections.push_back(connection);
            connection->connections.push_back(light);
        }
    }
    return grid;
}

// Visit the grid starting from a vertex, updating the min distance from a vertex on each light
void visit(const Grid& grid)
{
    std::queue<Light*> to_visit;

    const auto vertex = std::ranges::find_if(grid, [](const auto& entry) { return entry.second->is_vertex(); });
    if (vertex == grid.end()) {
        return;
    }
    to_visit.push(vertex->second.get());

    for (; !to_visit.empty(); to_visit.pop()) {
        const auto light = to_visit.front();
        const auto prev_distance = light->vertex_distance;

        light->vertex_distance = light->is_vertex()
            ? 0
            : 1 + std::ranges::min(light->connections, {}, &Light::vertex_distance)->vertex_distance;

        if (light->vertex_distance < prev_distance) {
            for (const auto connection : light->connections) {
                // Connection distance will most probably update
                to_visit.push(connection);
            }
        }
    }
}

int main()
{
    const auto grid = parse_input();

    visit(grid);

    // auto id_of = [&grid](const Light* light)
    // {
    //     const auto it = std::ranges::find_if(grid, [light](const auto& entry) { return light == entry.second.get(); });
    //     return it->first;
    // };
    // for (const auto& [id, light] : grid) {
    //     std::print(stderr, "{}:\t{}-", light->vertex_distance, id);
    //     for (const auto connection : light->connections) {
    //         std::print(stderr, "{},", id_of(connection));
    //     }
    //     std::println(stderr, "\b \b");
    // }

    const auto center = std::ranges::max_element(grid, {}, [](const auto& entry) { return entry.second->vertex_distance; });
    std::println("{}", center->first);

    return 0;
}
