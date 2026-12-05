//
// Created by Sam Leighton on 11/20/26.
//

#include "Graph.h"
#include <algorithm>
#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>

void Graph::add_vertex() {
    _adjacency_matrix.emplace_back();
    ++_vertices;
}

void Graph::add_edge(const unsigned int source, const unsigned int destination, const unsigned int weight) {
    // Source exceeds upper bound guard
    if (_vertices <= source) {
        throw std::out_of_range("Source vertex out of range");
    }

    // Destination exceed upper bound guard
    if (_vertices <= destination) {
        throw std::out_of_range("Destination vertex out of range");
    }

    if (_type == Type::UNDIRECTED) {
        if (source == destination) {
            _adjacency_matrix.at(source).insert({destination, weight});
        } else {
            _adjacency_matrix.at(source).insert({destination, weight});
            _adjacency_matrix.at(destination).insert({source, weight});
        }

        return;
    }

    _adjacency_matrix.at(source).insert({destination, weight});
}

const std::set<std::pair<unsigned int, unsigned int> > &Graph::neighbors(const unsigned int vertex) const {
    if (vertex >= _vertices) {
        throw std::out_of_range("Vertex out of range");
    }

    return _adjacency_matrix.at(vertex);
}

// First index should be source
// Last index should be destination
std::vector<int> Graph::shortest_path(const unsigned int source_vertex,
                                      const unsigned int destination_vertex) const {
    if (source_vertex >= _vertices || destination_vertex >= _vertices) {
        throw std::out_of_range("Source and/or destination vertex out of range");
    }

    std::vector distances(_vertices, std::numeric_limits<unsigned int>::max());
    std::vector previous(_vertices, -1);

    distances[source_vertex] = 0;

    std::priority_queue<std::pair<unsigned int, unsigned int>, std::vector<std::pair<unsigned int, unsigned int> >,
        std::greater<> > pq;

    pq.emplace(0, source_vertex);

    while (!pq.empty()) {
        const auto [first, second] = pq.top();
        pq.pop();

        const unsigned int distance = first;
        const unsigned int vertex = second;

        if (distance > distances[vertex]) {
            continue;
        }

        for (const auto [fst, snd]: neighbors(vertex)) {
            unsigned int neighbor_vertex = fst;

            if (const unsigned int weight = snd; distances[neighbor_vertex] > distance + weight) {
                distances[neighbor_vertex] = distance + weight;
                previous[neighbor_vertex] = vertex;
                pq.emplace(distances[neighbor_vertex], neighbor_vertex);
            }
        }
    }

    if (distances[destination_vertex] == std::numeric_limits<unsigned int>::max()) {
        throw std::out_of_range("Destination is not reachable.");
    }

    std::vector<int> path;
    unsigned int x = destination_vertex;
    while (x != -1) {
        path.push_back(x);
        x = previous[x];
    }
    std::reverse(path.begin(), path.end());
    return path;
}
