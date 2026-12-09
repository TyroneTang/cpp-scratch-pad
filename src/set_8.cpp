#include "set_8.hpp"
#include <algorithm>
#include <cstdint>
#include <array>
#include <print>
#include <queue>
#include <utility>
#include <vector>

struct ObstacleCluster {
    int min_r;
    int max_r;
    int min_c;
    int max_c;
    int cell_count;
};

std::vector<ObstacleCluster> extract_obstacle_cluster(
    const std::vector<std::vector<int>>& grid,
    int min_cells
) {
    // empty guard
    if (grid.empty() || grid[0].empty()) return {};

    // define dimensions
    const int rows = static_cast<int>(grid.size());
    const int cols = static_cast<int>(grid[0].size());

    // init visited grids
    std::vector<std::vector<uint8_t>> visited (
        grid.size(), // copy rows
        std::vector<uint8_t>(grid[0].size(),0) // each row = cols copies of 0
    );

    // create directions
    std::array<std::pair<int, int>, 4> directions = {
        {{-1, 0}, {1, 0}, {0, -1}, {0, 1}}
    };

    // init results
    std::vector<ObstacleCluster> results;

    // loop to check and only start BFS on clustered obstacles
    for (std::size_t r = 0; r < grid.size(); ++ r) {
        for (std::size_t c = 0; c < grid[0].size(); ++c) {
            // go next:
            // - visited
            // - not an obstacle
            if (grid[r][c] == 0 || visited[r][c] == 1) {
                continue;
            }

            int ir = static_cast<int>(r);
            int ic = static_cast<int>(c);

            // run BFS on obstacle.
            // grid = 1 (obstacle); visited = 0 (unvisited obstacle);
            std::queue<std::pair<int, int>> q;
            ObstacleCluster cluster {
                ir,ir,ic,ic,0};

            // mark visisted
            visited[r][c] = 1;

            // add to queue
            q.emplace(ir, ic);

            // loop (to move to the next cell)
            while (!q.empty()) {
                // pop from the queue
                // cr = cluster row, cc = cluster col
                auto [cr, cc] = std::move(q.front());
                q.pop();

                // update custer
                cluster.min_r = std::min(cluster.min_r, cr);
                cluster.max_r = std::max(cluster.max_r, cr);
                cluster.min_c = std::min(cluster.min_c, cc);
                cluster.max_c = std::max(cluster.max_c, cc);
                cluster.cell_count += 1;

                // for loop to check dir
                for (const auto& [dr, dc]: directions) {
                    auto nr = cr + dr;
                    auto nc = cc + dc;

                    // check bounds
                    if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;

                    // updated visited
                    auto unsigned_nr = std::size_t(nr);
                    auto unsigned_nc = std::size_t(nc);

                    // unvisited & is occupied
                    if (grid[unsigned_nr][unsigned_nc] == 1 && visited[unsigned_nr][unsigned_nc] == 0) {
                        // mark visited
                        visited[unsigned_nr][unsigned_nc] = 1;
                        q.emplace(nr, nc);
                    }
                }


            }

            // noise filter
            if (cluster.cell_count >= min_cells) {
                results.emplace_back(cluster);
            }
        }
    }
    for (const auto& c : results) {
        std::println("[r: {}..{}, c: {}..{}, cells: {}]",
                c.min_r, c.max_r, c.min_c, c.max_c, c.cell_count);
}
    return results;
}

std::vector<ObstacleCluster> extract_obstacle_cluster_2(std::vector<std::vector<int>>& grid, int min_cells) {
    // guard
    if (grid.empty() || grid[0].empty()) return {};

    // init the dimentions
    const int rows = static_cast<int>(grid.size());
    const int cols = static_cast<int>(grid[0].size()); 

    // init the visited grid
    std::vector<std::vector<uint8_t>> visited(
        grid.size(),
        std::vector<uint8_t>(grid[0].size(), 0) // init with length and all 0s
    );

    // setup directions
    std::array<std::pair<int, int>, 4> directions = {
        // up (r), down (r), left (c), right (c)
        {{1, 0}, {-1, 0}, {0, 1}, {0, -1}}
    };

    // setup results
    std::vector<ObstacleCluster> results;

    // for loop:
    for (std::size_t r = 0; r < grid.size(); ++r) {
        for (std::size_t c = 0; c < grid[0].size(); ++c) {
            // check if visited or not part of cluster
            if (grid[r][c] == 0 || visited[r][c] == 1) continue;

            const int ir = static_cast<int>(r);
            const int ic = static_cast<int>(c);

            // init a cluster
            ObstacleCluster cluster {
                ir,
                ir,
                ic,
                ic,
                0
            };
            // update visitation
            visited[r][c] = 1;

            // perform a BFS to search for the 
            // surrounding cluster

            // 1. init a queue
            std::queue<std::pair<int, int>> queue;
            queue.emplace(ir, ic);

            // loop queue
            while (!queue.empty()) {
                // remove from queue
                // pop from front
                auto [curr_r, curr_c] = std::move(queue.front());
                queue.pop();

                // add directions
                for (const auto& [dr, dc]: directions) {
                    int next_r = curr_r + dr;
                    int next_c = curr_c + dc;

                    // check bounds
                    if (next_r < 0 || next_r >= rows || next_c < 0 || next_c >= cols) continue;

                    // update Obstacle
                    cluster.min_c = std::min(cluster.min_c, )


                    // update visited
                    visited[static_cast<std::size_t>(next_r)][next_c]
                }
            }
        }
    }

    return results;

}

const std::vector<std::vector<int>> grid = {
    {1, 1, 0, 0, 0, 1},
    {1, 0, 0, 1, 1, 0},
    {0, 0, 0, 1, 1, 0},
    {0, 1, 0, 0, 0, 0}
};

void run_set_8() {
    extract_obstacle_cluster(grid, 2);
}