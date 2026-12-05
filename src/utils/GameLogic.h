//
// Created by sk8er on 12/4/2026.
//

#ifndef SLIDING_PUZZLE_GAME_LOGIC_H
#define SLIDING_PUZZLE_GAME_LOGIC_H
#include <algorithm>
#include <random>
#include <vector>

class GameLogic {
public:
    static bool isSolvableBoard(const std::vector<int> &board, const unsigned int rows, const unsigned int cols) {
        int inversions = 0;
        int blankIndex = -1;
        const int total = rows * cols;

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
            return (inversions % 2 == 0);
        }

        // Even number of columns so find blank tile while viewing rows from the bottom up
        // this way the blank tile is always at row "0" aka, the bottom row
        const int blankRowFromTop = blankIndex / cols;
        const int blankRowFromBottom = (rows - 1) - blankRowFromTop;
        return (inversions + blankRowFromBottom) % 2 == 0;
    }

    static std::vector<int> generateSolvableBoard(const int rows, const int cols) {
        const int total = rows * cols;
        std::vector<int> board(total);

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
};
#endif //SLIDING_PUZZLE_GAME_LOGIC_H
