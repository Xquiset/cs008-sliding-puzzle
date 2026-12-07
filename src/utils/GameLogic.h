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

// Graph BoardNode with stored cost distance and f = g + h value
struct BoardNode {
    Board board;
    int cost, dist, f;

    BoardNode(Board board, const int cost, const int dist) : board(std::move(board)), cost(cost), dist(dist) {
        f = cost + dist;
    }
};

// Simple BoardHash for use in unordered_map and unordered_set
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
    static int manhattan_dist(const Board &board, const int cols) {
        int sum = 0;
        for (int i = 0; i < board.size(); ++i) {
            const int t = board[i];
            if (t == 0) continue; // Skip counting the blank tile
            const int goal = t - 1;
            sum += std::abs(i / cols - goal / cols) + std::abs(i % cols - goal % cols);
        }
        return sum;
    }

    static int goalRow(const int tile, const int cols) {
        return (tile - 1) / cols;
    }

    static int goalCol(const int tile, const int cols) {
        return (tile - 1) % cols;
    }

    // Slots a and b conflict when their current order is the reverse of their goal order.
    static bool inConflict(const std::vector<int> &goal_slots, const int a, const int b) {
        if (goal_slots[a] == -1 || goal_slots[b] == -1) return false;

        const bool a_is_before_b = a < b;
        const bool a_belongs_before_b = goal_slots[a] < goal_slots[b];
        return a_is_before_b != a_belongs_before_b;
    }

    // Accumulate other tiles in the line which this slot's tile conflicts with.
    static int conflictCount(const std::vector<int> &goal_slots, const int slot) {
        int count = 0;
        for (int other = 0; other < static_cast<int>(goal_slots.size()); ++other) {
            if (other != slot && inConflict(goal_slots, slot, other)) ++count;
        }
        return count;
    }

    // repeatedly pull out the most-conflicted tile until no conflicts remain, charging 2 moves per tile pulled out.
    static int lineConflictCost(std::vector<int> goal_slots) {
        int extra_moves = 0;

        while (true) {
            int worst_slot = -1;
            int worst_count = 0;

            for (int slot = 0; slot < static_cast<int>(goal_slots.size()); ++slot) {
                if (goal_slots[slot] == -1) continue;

                if (const int count = conflictCount(goal_slots, slot); count > worst_count) {
                    worst_count = count;
                    worst_slot = slot;
                }
            }

            if (worst_slot == -1) return extra_moves; // no conflicts left

            goal_slots[worst_slot] = -1; // that tile steps out of the line
            extra_moves += 2;
        }
    }

    // Additional heuristic cost which more accurately represents the effect of the boards current state
    // when trying to traverse towards the end-goal board. Finds and accounts for 2 extra moves when
    // a given cell is in linear conflict with the goal state which manhattan distance alone does not find.
    // Also stays admissible.
    static int linearConflictCost(const Board &board, const int rows, const int cols) {
        int extra_moves = 0;

        // Check conflict states for every row
        for (int row = 0; row < rows; ++row) {
            std::vector goal_slots(cols, -1);
            for (int col = 0; col < cols; ++col) {
                // Only tiles whose goal is in this row count
                if (const int tile = board[row * cols + col]; tile != 0 && goalRow(tile, cols) == row) {
                    goal_slots[col] = goalCol(tile, cols);
                }
            }
            extra_moves += lineConflictCost(goal_slots);
        }

        // Check conflict states for every column
        for (int col = 0; col < cols; ++col) {
            std::vector goal_slots(rows, -1);
            for (int row = 0; row < rows; ++row) {
                // Only tiles whose goal is in this column count
                if (const int tile = board[row * cols + col]; tile != 0 && goalCol(tile, cols) == col) {
                    goal_slots[row] = goalRow(tile, cols);
                }
            }
            extra_moves += lineConflictCost(goal_slots);
        }

        return extra_moves;
    }

    // Locates row x col index of the blank tile in an n x m puzzle board
    static std::pair<int, int> findBlankIndex(const Board &board, const int cols) {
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
        auto [row_of_blank, col_of_blank] = findBlankIndex(board, cols);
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

    // Determines if a given board vector is solvable for an n x m board
    static bool isSolvableBoard(const Board &board, const int rows, const int cols) {
        int inversions = 0;
        int blankIndex = -1;
        const int total = rows * cols;

        // Accumulate inversions needed to reach the end-goal board state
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

public:
    // Generates a solvable n x m puzzle board
    static Board generateSolvableBoard(const int rows, const int cols) {
        // Init board with total cells allocated
        const int total = rows * cols;
        Board board(total);

        // Generate complete n x m board in order
        for (int i = 0; i < total; ++i) {
            board[i] = i;
        }

        // Use seeded RNG to shuffle the board state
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
        // Somehow got an unsolvable board so return no path
        if (!isSolvableBoard(starting_board, rows, cols)) return {};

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

        // Init this starting board to always have cost 0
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

            // Build traversal path by walking backwards through parent map
            if (board == goal_board) {
                std::vector<Board> traversal_path;
                while (board != starting_board) {
                    traversal_path.emplace_back(board);
                    board = parent[board];
                }

                // Reverse order so we get start -> end
                std::reverse(traversal_path.begin(), traversal_path.end());
                return traversal_path;
            }

            // Mark board as visited
            closed.insert(board);

            // Get all possible neighbor boards and travers the list
            for (auto &neighbor_board: neighborBoards(board, rows, cols)) {
                // Board has already been tested guard
                if (closed.find(neighbor_board) != closed.end()) {
                    continue;
                }

                // Increment cost of the current board
                int cost = graph[board] + 1;

                // Check if neighbor board has a cost yet or if the new cost is less than the old one
                if (auto it = graph.find(neighbor_board); it == graph.end() || cost < it->second) {
                    graph[neighbor_board] = cost;
                    parent[neighbor_board] = board;

                    // Add neighbor board to the p_q with new f = g + h
                    open.emplace(neighbor_board, cost,
                                 manhattan_dist(neighbor_board, cols) + linearConflictCost(neighbor_board, rows, cols));
                }
            }
        }

        // Last resort, final path was never found
        return {};
    }
};
#endif //SLIDING_PUZZLE_GAME_LOGIC_H
