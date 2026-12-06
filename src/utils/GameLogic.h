//
// Created by sk8er on 12/4/2026.
//

#ifndef SLIDING_PUZZLE_GAME_LOGIC_H
#define SLIDING_PUZZLE_GAME_LOGIC_H

#include <algorithm>
#include <random>
#include <set>
#include <utility>
#include <vector>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <stdexcept>
#include <cmath>

using Board = std::vector<int>;

struct BoardNode {
    Board board;
    int cost, dist, f;

    BoardNode(Board board, const int cost, const int dist) : board(std::move(board)), cost(cost), dist(dist) {
        f = cost + dist;
    }
};

struct BoardHash {
    size_t operator()(const Board &board) const {
        size_t h = 0;
        for (const int v: board) {
            h = h * (board.size() + 1) + v;
        }
        return h;
    }
};

class GameLogic {
    struct BoardComparator {
        bool operator()(const BoardNode &board1, const BoardNode &board2) const {
            if (board1.f != board2.f) return board1.f > board2.f;
            return board1.dist > board2.dist;
        }
    };

    // Heuristic function for A*
    static int manhattan_dist(const Board &board, const int rows, const int cols) {
        int sum = 0;
        for (int i = 0; i < board.size(); ++i) {
            const int t = board[i];
            if (t == 0) continue; // Skip counting the blank tile
            const int goal = t - 1;
            sum += std::abs(i / cols - goal / cols) + std::abs(i % cols - goal % cols);
        }
        return sum;
    }

    // Locates row x col index of the blank tile in an n x m puzzle board
    static std::pair<int, int> findBlankIndex(const Board &board, const int rows, const int cols) {
        for (int i = 0; i < board.size(); ++i) {
            if (const int t = board[i]; t != 0) continue;
            return {i / cols, i % cols};
        }

        return {-1, -1};
    }

    // Get _cells vector index for a given row and column
    static std::size_t index(const int row, const int col, const int rows, const int cols) {
        if (row >= rows || col >= cols || row < 0 || col < 0)
            throw std::out_of_range("PuzzleGrid: cell out of range");

        return static_cast<std::size_t>(row) * cols + col;
    }

    // Finds all possible neighboring boards for the current board
    // skips any row x col combo that DNE
    static std::vector<Board> neighborBoards(const Board &board, const int rows, const int cols) {
        auto [row_of_blank, col_of_blank] = findBlankIndex(board, rows, cols);
        std::vector<std::pair<int, int> > neighbor_cells = {
            {row_of_blank - 1, col_of_blank}, // top neighbor
            {row_of_blank + 1, col_of_blank}, // bottom neighbor
            {row_of_blank, col_of_blank - 1}, // left neighbor
            {row_of_blank, col_of_blank + 1}, // right neighbor
        };
        std::vector<Board> neighbor_boards;

        for (auto [row,col]: neighbor_cells) {
            // Precheck index exception for slight performance boost
            if (row < 0 || col < 0 || row >= rows || col >= cols) continue;
            const std::size_t neighbor_index = index(row, col, rows, cols);
            Board copy = board;
            std::swap(copy[index(row_of_blank, col_of_blank, rows, cols)], copy[neighbor_index]);
            neighbor_boards.emplace_back(copy);
        }
        return neighbor_boards;
    }

public:
    // Determines if a given board vector is solvable for an n x m board
    static bool isSolvableBoard(const Board &board, const int rows, const int cols) {
        int inversions = 0;
        int blankIndex = -1;
        const int total = rows * cols;

        // Accumulate inversions needed to reach goal board state
        for (int i = 0; i < total; ++i) {
            if (board[i] == 0) {
                blankIndex = i;
                continue;
            }

            for (int j = i + 1; j < total; ++j) {
                if (board[j] == 0) continue;
                if (board[i] > board[j]) {
                    ++inversions;
                }
            }
        }

        // Odd number of columns so solvable if inversions are even
        if (cols % 2 == 1) {
            return inversions % 2 == 0;
        }

        // Even number of columns so find blank tile while viewing rows from the bottom up
        // this way the blank tile is always at row "0" aka, the bottom row
        const int blankRowFromTop = blankIndex / cols;
        const int blankRowFromBottom = rows - 1 - blankRowFromTop;
        return (inversions + blankRowFromBottom) % 2 == 0;
    }

    // Generates a solvable n x m puzzle board
    static Board generateSolvableBoard(const int rows, const int cols) {
        const int total = rows * cols;
        Board board(total);

        for (int i = 0; i < total; ++i) {
            board[i] = i;
        }

        std::random_device rand;
        std::mt19937 gen(rand());
        std::shuffle(board.begin(), board.end(), gen);

        if (!isSolvableBoard(board, rows, cols)) {
            // Swap the first two non-zero tiles to flip inversion parity
            int first = -1, second = -1;
            for (int i = 0; i < total; ++i) {
                if (board[i] == 0) continue;

                if (first == -1) first = i;
                else {
                    second = i;
                }
            }
            std::swap(board[first], board[second]);
        }

        return board;
    }

    // Theoretically solves any n x m puzzle board using the A* Path finding algorithm
    // with manhattan distance as the heuristic functions.
    // Returns the vector of boards to traverse from the starting board to the goal state board
    static std::vector<Board>
    solveBoard(const Board &starting_board, const int rows, const int cols) {
        // Create the end goal board
        Board goal_board(starting_board.size());
        for (int i = 0; i < goal_board.size(); ++i) {
            if (i == goal_board.size() - 1) {
                goal_board[i] = 0;
            } else {
                goal_board[i] = i + 1;
            }
        }

        std::unordered_map<Board, int, BoardHash> graph;
        std::unordered_map<Board, Board, BoardHash> parent;

        graph[starting_board] = 0;
        parent[starting_board] = starting_board;

        std::priority_queue<BoardNode, std::vector<BoardNode>, BoardComparator> open;
        std::unordered_set<Board, BoardHash> closed;

        open.emplace(starting_board, 0, 0);

        while (!open.empty()) {
            Board board = open.top().board;
            open.pop();

            // Board has already been tested guard
            if (closed.find(board) != closed.end()) {
                continue;
            }

            if (board == goal_board) {
                std::vector<Board> traversal_path;
                while (board != starting_board) {
                    traversal_path.emplace_back(board);
                    board = parent[board];
                }
                std::reverse(traversal_path.begin(), traversal_path.end());
                return traversal_path;
            }

            closed.insert(board);

            for (auto &neighbor_board: neighborBoards(board, rows, cols)) {
                // Board has already been tested guard
                if (closed.find(neighbor_board) != closed.end()) {
                    continue;
                }

                int cost = graph[board] + 1;

                if (auto it = graph.find(neighbor_board); it == graph.end() || cost < it->second) {
                    graph[neighbor_board] = cost;
                    parent[neighbor_board] = board;
                    open.emplace(neighbor_board, cost, manhattan_dist(neighbor_board, rows, cols));
                }
            }
        }

        return {};
    }
};
#endif //SLIDING_PUZZLE_GAME_LOGIC_H
