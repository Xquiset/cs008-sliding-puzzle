//
// Created by Sam Leighton on 11/16/26.
//

#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <set>

enum class Type {
    DIRECTED,
    UNDIRECTED
};

class Graph {
    unsigned int _vertices = 0;
    Type _type;

    /**
     * Vertex Adjacency Matrix
     * Row index pertains to a specific source vertex, i.e. index 1 = vertex 1
     * Row data is a list of neighboring vertices that have been joined to source
     * as an edge.
     */
    std::vector<std::set<std::pair<unsigned int, unsigned int> > > _adjacency_matrix;

public:
    explicit Graph(const Type type = Type::UNDIRECTED) : _type(type) {
    }

    explicit Graph(const std::initializer_list<std::set<std::pair<unsigned int, unsigned int> > > &initializer_matrix,
                   const Type type = Type::UNDIRECTED) : _type(type), _adjacency_matrix(initializer_matrix) {
        _vertices = initializer_matrix.size();
    }

    void add_vertex();

    void add_edge(unsigned int source, unsigned int destination, unsigned int weight);

    [[nodiscard]] const std::set<std::pair<unsigned int, unsigned int> > &neighbors(unsigned int vertex) const;

    [[nodiscard]] std::vector<int> shortest_path(unsigned int source_vertex, unsigned int destination_vertex) const;

    
};

#endif //GRAPH_H
