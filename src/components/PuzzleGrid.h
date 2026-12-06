//
// Layout-only, cell-addressed grid for the sliding puzzle.
//

#pragma once

#ifndef SLIDING_PUZZLE_PUZZLE_GRID_H
#define SLIDING_PUZZLE_PUZZLE_GRID_H

#include <functional>
#include <memory>
#include <algorithm>
#include <vector>
#include <Malena/Core/Component.h>
#include <Malena/Core/Core.h>
#include <Malena/Animation/Animate.h>
#include "../AppManifest.h"

// Arranges items on a rows x cols grid of equally sized cells. A cell may be
// empty (the blank tile) which would be represented by a nullptr.
template<typename T>
class PuzzleGrid : public ml::ComponentWith<AppManifest>, public ml::Themeable {
    // Ensure type T inherits ml::Core
    static_assert(std::is_base_of_v<Core, T>);

    ml::RectangleWith<AppManifest> _bg;

    unsigned _rows = 0;
    unsigned _cols = 0;
    float _spacing = 0.f;
    sf::Vector2f _origin{0.f, 0.f};
    std::vector<std::unique_ptr<T> > _cells; // row-major, nullptr = empty

    // Get _cells vector index for any given row and column
    [[nodiscard]] std::size_t index(const unsigned row, const unsigned col) const {
        if (row >= _rows || col >= _cols)
            throw std::out_of_range("PuzzleGrid: cell out of range");

        return static_cast<std::size_t>(row) * _cols + col;
    }

    // Calculates the size for each cell in the puzzle grid
    [[nodiscard]] sf::Vector2f cellSize() const {
        sf::Vector2f size{0.f, 0.f};

        for (const auto &item: _cells) {
            if (!item) continue;
            const sf::FloatRect b = item->getGlobalBounds();
            size.x = std::max(size.x, b.size.x);
            size.y = std::max(size.y, b.size.y);
        }

        return size;
    }

    // Determine the current position of a cell
    [[nodiscard]] sf::Vector2f cellPosition(const unsigned row, const unsigned col) const {
        const sf::Vector2f cell = cellSize();
        return {
            _origin.x + static_cast<float>(col) * (cell.x + _spacing),
            _origin.y + static_cast<float>(row) * (cell.y + _spacing)
        };
    }

    // Reposition the grid based on current origin and spacing settings
    void relayout() const {
        for (unsigned row = 0; row < _rows; ++row) {
            for (unsigned col = 0; col < _cols; ++col) {
                // Check we have a valid component stored within the cell, in case of nullptr cell
                if (auto &item = _cells[index(row, col)]) {
                    // Cancel any ongoing animations that may be occurring
                    item->animate().cancel();

                    // Reposition item for current origin and spacing
                    item->setPosition(cellPosition(row, col));
                }
            }
        }
    }

public:
    PuzzleGrid(const unsigned rows, const unsigned cols) {
        _bg.setEnabled(false);
        resize(rows, cols);
        addComponent(_bg);
    }

    // ---- Getters ----

    [[nodiscard]] float getSpacing() const {
        return _spacing;
    }

    [[nodiscard]] sf::Vector2f getPosition() const override {
        return _origin;
    }

    [[nodiscard]] sf::FloatRect getGlobalBounds() const override {
        const sf::Vector2f cell = cellSize();
        const float w = static_cast<float>(_cols) * cell.x + static_cast<float>(_cols > 0 ? _cols - 1 : 0) * _spacing;
        const float h = static_cast<float>(_rows) * cell.y + static_cast<float>(_rows > 0 ? _rows - 1 : 0) * _spacing;
        if (cell.x == 0.f && cell.y == 0.f) return {_origin, {0.f, 0.f}};
        return {_origin, {w, h}};
    }

    [[nodiscard]] T *getCell(const unsigned row, const unsigned col) const {
        return _cells[index(row, col)].get();
    }

    [[nodiscard]] unsigned int rows() const {
        return _rows;
    }

    [[nodiscard]] unsigned int cols() const {
        return _cols;
    }

    // ---- Setters ----

    // a and b are {row, col}.
    void swapCells(const sf::Vector2u a, const sf::Vector2u b, const float seconds,
                   std::function<void()> onComplete = {}) {
        auto &slot_a = _cells[index(a.x, a.y)];
        auto &slot_b = _cells[index(b.x, b.y)];

        // Swap the cells in memory
        std::swap(slot_a, slot_b);

        // Perform the visual swap on the grid
        if (slot_a) {
            slot_a->animate().move(cellPosition(a.x, a.y), seconds, ml::Easing::EaseOutCubic, std::move(onComplete));
            onComplete = nullptr;
        }
        if (slot_b)
            slot_b->animate().move(cellPosition(b.x, b.y), seconds, ml::Easing::EaseOutCubic,
                                   std::move(onComplete));
    }

    // Resets the board to the new size
    // Destroys all items with _cells.clear
    void resize(const unsigned rows, const unsigned cols) {
        _rows = rows;
        _cols = cols;

        _cells.clear();

        _cells.resize(static_cast<std::size_t>(rows) * cols);
    }

    // Puts the item in the first empty cell (row-major).
    // Returns false and destroys the item if the grid is full.
    bool addItem(std::unique_ptr<T> item) {
        const auto slot = std::find(_cells.begin(), _cells.end(), nullptr);
        if (slot == _cells.end() || !item) return false;

        addComponent(*item);
        *slot = std::move(item);
        relayout();

        return true;
    }

    // Nullify this particular cell
    void clearCell(const unsigned row, const unsigned col) {
        _cells[index(row, col)].reset();
        relayout();
    }

    // Create/overwrite the current cell @ row,col
    void setCell(const unsigned row, const unsigned col, std::unique_ptr<T> item) {
        auto &cell = _cells[index(row, col)];
        if (item) addComponent(*item);
        cell = std::move(item);
        relayout();
    }

    void setSpacing(const float spacing) {
        _spacing = spacing;
        relayout();
    }

    // Repositions the entire puzzle grid
    void setPosition(const sf::Vector2f &position) override {
        _origin = position;
        relayout();
        _bg.setSize(
            {(cellSize().x + _spacing) * _cols + 10.f, (cellSize().y + _spacing) * _rows + 10.f});
        _bg.setPosition({position.x - 12.f, position.y - 12.f});
    }

    void onThemeApplied(const ml::Theme &theme) override {
        if (isThemeLocked()) return;

        // Woody background with slight opacity
        _bg.setFillColor(sf::Color(148, 110, 74, 75));
        _bg.setRadius(theme.radius);
    }
};

#endif //SLIDING_PUZZLE_PUZZLE_GRID_H
