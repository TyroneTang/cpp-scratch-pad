#include "set_7.hpp"
#include <functional>
#include <string>
#include <vector>
#include <deque>
#include <iostream>
#include <map>
#include <unordered_map>
#include <print>
#include <queue>

using Edge = std::pair<std::string, std::string>;

std::vector<std::string> resolve_pipeline_order(const std::vector<std::string>& nodes, const std::vector<Edge>& edges) {
    // 1. create adj list
    std::unordered_map<std::string, std::vector<std::string>> adj_list;

    for (std::size_t i = 0; i < edges.size(); ++i) {
        auto& edge = edges[i];

        adj_list[edge.first].push_back(edge.second);
    }

    std::println("\n Adj list: {}", adj_list);

    // 2. create in degree list
    // use ordered map for lexicographically smallest module name first
    std::unordered_map<std::string, std::size_t> in_degree;
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        auto& mod = nodes[i];
        in_degree[mod] = 0;
    }

    std::println("\n BEF indegree: {}", in_degree);

    // count in coming edge in each node
    for (const auto& [key, neighbors]: adj_list) {
        if (neighbors.empty()) continue;

        // loop through neigbors & count incoming
        for (std::size_t i = 0; i < neighbors.size(); ++i) {
            auto& neighbor = neighbors[i];
            in_degree[neighbor] += 1;
        }
    }

    std::println("\n AFT indegree: {}", in_degree);

    // enqueue all indegree nodes with 0 first
    std::priority_queue<std::string, std::vector<std::string>, std::greater<>> pq;

    for (const auto& [key, node]: in_degree) {
        if (node == 0) {
            pq.push(key);
        }
    }

    std::vector<std::string> topo_order;

    // process queue
    while (!pq.empty()) {
        auto current = pq.top();
        pq.pop();

        topo_order.emplace_back(current);

        // update list of neighbors
        auto& neighbor_list = adj_list[current];

        for (std::size_t n = 0; n < neighbor_list.size(); ++n) {
            auto& neighbor = neighbor_list[n];
            in_degree[neighbor] -= 1;

            if (in_degree[neighbor] == 0) {
                pq.push(neighbor);
            }
        }

    }

    std::println("\n Check final topo order: {}", topo_order);

    if (topo_order.size() != nodes.size()) {
        return {}; // cycle detected
    }

    return topo_order;
}

void run_set_7() {
        std::vector<std::string> nodes = {
        "controller", "planner", "prediction",
        "perception", "localization", "map_loader"
    };
    std::vector<std::pair<std::string, std::string>> edges = {
        {"localization", "perception"},
        {"map_loader", "perception"},
        {"perception", "prediction"},
        {"perception", "planner"},
        {"prediction", "planner"},
        {"planner", "controller"}
    };

    resolve_pipeline_order(nodes, edges);
}