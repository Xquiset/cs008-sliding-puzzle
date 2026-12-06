//
// Created by sk8er on 10/19/2026.
//

#pragma once

#ifndef INC_AUTO_SUGGEST_IDLE_SCENE_H
#define INC_AUTO_SUGGEST_IDLE_SCENE_H

#include <Malena/Core/Component.h>
#include <Malena/Animation/Animate.h>

#include <memory>

#include "../AppManifest.h"
#include "../components/Header.h"
#include "../components/Sidebar.h"
#include "../components/PuzzleGrid.h"
#include "../components/PuzzlePiece.h"
#include "../utils/GameLogic.h"
#include "../utils/Positioning.h"
#include "Malena/Graphics/Controls/List.h"


class GameScene : public ml::ComponentWith<AppManifest>, public ml::Themeable {
public:
    // Defaults puzzle grid to a 3x3 for construction’s sake
    GameScene() : _header(get(Text::AppTitle)), _puzzle_grid({3, 3}) {
        _puzzle_grid.setSpacing(10.f);
        _randomize_btn.setFont(get(Fonts::Main));
        _solve_btn.setFont(get(Fonts::Main));
        _back_to_start_btn.setFont(get(Fonts::Main));

        layout(static_cast<sf::Vector2f>(ml::WindowManager::getWindow().getSize()));

        // Populate grid with random puzzle pieces
        for (int i = 0; i < _puzzle_grid.rows(); ++i) {
            for (int j = 0; j < _puzzle_grid.cols(); ++j) {
                _puzzle_grid.addItem(std::make_unique<PuzzlePiece>(i + j + 1 + 2 * i));
            }
        }

        // Clear last grid cell to allow for one empty puzzle space
        _puzzle_grid.clearCell(_puzzle_grid.rows() - 1, _puzzle_grid.cols() - 1);
        _puzzle_grid.centerInWindow();

        // Create sidebar menu
        _sidebar.setSize({
            _puzzle_grid.getGlobalBounds().size.x / 1.25f,
            _puzzle_grid.getGlobalBounds().size.y + _puzzle_grid.getGlobalBounds().size.y * (1.f / 3.f)
        });
        _sidebar.setRightOf(_puzzle_grid, 125.f);
        _sidebar.setPosition({
            _sidebar.getPosition().x,
            _sidebar.getPosition().y - (_sidebar.getGlobalBounds().size.y - _puzzle_grid.getGlobalBounds().size.y) /
            2.f,
        });

        addComponent(_bg);
        addComponent(_header);
        addComponent(_puzzle_grid);
        addComponent(_sidebar);

        const sf::Vector2f sidebar_button_size = {_sidebar.getGlobalBounds().size.x - 20.f, 45.f};

        // Setup and add randomize button to sidebar
        _randomize_btn.setSize(sidebar_button_size);
        _randomize_btn.setString("Randomize Board");

        _randomize_btn.onClick([this] {
            // Rebuild a blank puzzle grid
            _puzzle_grid.resize(_puzzle_grid.rows(), _puzzle_grid.cols());
            stopPlayback();

            const auto random_board(GameLogic::generateSolvableBoard(_puzzle_grid.rows(), _puzzle_grid.cols()));
            for (int i = 0; i < random_board.size(); ++i) {
                if (random_board[i] == 0) continue;

                int value = random_board[i];
                _puzzle_grid.setCell(i / _puzzle_grid.cols(), i % _puzzle_grid.cols(),
                                     std::make_unique<PuzzlePiece>(value));
            }
        });
        _randomize_btn.onHover([this] {
            _randomize_btn.setOutlineColor(ml::ThemeManager::get().borderFocus);
        });
        _randomize_btn.onUnhover([this] {
            _randomize_btn.setOutlineColor(ml::ThemeManager::get().border);
        });

        _sidebar.addItem(_randomize_btn);

        _solve_btn.setSize(sidebar_button_size);
        _solve_btn.setString("Solve Board");

        _solve_btn.onHover([this] {
            _solve_btn.setOutlineColor(ml::ThemeManager::get().borderFocus);
        });
        _solve_btn.onUnhover([this] {
            _solve_btn.setOutlineColor(ml::ThemeManager::get().border);
        });
        _solve_btn.onClick([this] {
            // Playing current solution guard
            if (_playing) return;

            // Convert puzzle grid to board vector
            std::vector<int> current_board;
            for (int i = 0; i < _puzzle_grid.rows(); ++i) {
                for (int j = 0; j < _puzzle_grid.cols(); ++j) {
                    PuzzlePiece *piece = _puzzle_grid.getCell(i, j);
                    if (!piece) {
                        current_board.emplace_back(0);
                    } else {
                        current_board.emplace_back(piece->getValue());
                    }
                }
            }

            _playback = GameLogic::solveBoard(current_board, _puzzle_grid.rows(), _puzzle_grid.cols());

            // Traversal path had no results for some reason ????
            if (_playback.empty()) return;

            _blank_index = std::find(current_board.begin(), current_board.end(), 0) - current_board.begin();
            _playback_step = 0;
            _playing = true;
            playNextStep();
        });

        _sidebar.addItem(_solve_btn);

        _back_to_start_btn.setSize(sidebar_button_size);
        _back_to_start_btn.setString("Back to Start");

        _back_to_start_btn.onClick([this] {
            stopPlayback();
        });
        _back_to_start_btn.onHover([this] {
            _back_to_start_btn.setOutlineColor(ml::ThemeManager::get().borderFocus);
        });
        _back_to_start_btn.onUnhover([this] {
            _back_to_start_btn.setOutlineColor(ml::ThemeManager::get().border);
        });

        _sidebar.addItem(_back_to_start_btn);

        GameScene::onThemeApplied(ml::ThemeManager::get());
    }

    void onThemeApplied(const ml::Theme &theme) override {
        if (isThemeLocked()) return;

        _bg.setFillColor(theme.background);

        _randomize_btn.setFillColor(theme.surface);
        _randomize_btn.setTextColor(theme.onSurface);
        _randomize_btn.setOutlineThickness(theme.borderThickness);
        _randomize_btn.setCharacterSize(theme.fontSize);
        _randomize_btn.setRadius(theme.radius);
        _randomize_btn.setOutlineColor(ml::ThemeManager::get().border);

        _solve_btn.setFillColor(theme.surface);
        _solve_btn.setTextColor(theme.onSurface);
        _solve_btn.setOutlineThickness(theme.borderThickness);
        _solve_btn.setCharacterSize(theme.fontSize);
        _solve_btn.setRadius(theme.radius);
        _solve_btn.setOutlineColor(ml::ThemeManager::get().border);

        _back_to_start_btn.setFillColor(theme.surface);
        _back_to_start_btn.setTextColor(theme.onSurface);
        _back_to_start_btn.setOutlineThickness(theme.borderThickness);
        _back_to_start_btn.setCharacterSize(theme.fontSize);
        _back_to_start_btn.setRadius(theme.radius);
        _back_to_start_btn.setOutlineColor(ml::ThemeManager::get().border);
    }

    void layout(sf::Vector2f size) {
        _bg.setSize(size);
        _header.setSize({size.x, 66.f});
        _header.setPosition(_bg.getPosition());

        // Reposition and anchor sidebar
        _sidebar.setRightOf(_puzzle_grid, 125.f);
        _sidebar.setPosition({
            _sidebar.getPosition().x,
            _sidebar.getPosition().y - (_sidebar.getGlobalBounds().size.y - _puzzle_grid.getGlobalBounds().size.y) /
            2.f,
        });
        _randomize_btn.centerHorizontally(_sidebar);
        _solve_btn.centerHorizontally(_sidebar);
        _back_to_start_btn.centerHorizontally(_sidebar);
    }

    void setBoardDimensions(const unsigned int rows, const unsigned int columns) {
        _puzzle_grid.resize(rows, columns);
        stopPlayback();

        // Recreate all the puzzle pieces
        for (int i = 0; i < _puzzle_grid.rows(); ++i) {
            for (int j = 0; j < _puzzle_grid.cols(); ++j) {
                _puzzle_grid.addItem(std::make_unique<PuzzlePiece>(i + j + (columns - 1) * i + 1));
            }
        }

        // Clear last grid cell to allow for one empty puzzle space
        _puzzle_grid.clearCell(_puzzle_grid.rows() - 1, _puzzle_grid.cols() - 1);
        _puzzle_grid.centerInWindow();

        // Reposition and anchor sidebar
        _sidebar.setRightOf(_puzzle_grid, 125.f);
        _sidebar.setPosition({
            _sidebar.getPosition().x,
            _sidebar.getPosition().y - (_sidebar.getGlobalBounds().size.y - _puzzle_grid.getGlobalBounds().size.y) /
            2.f,
        });
        _randomize_btn.centerHorizontally(_sidebar);
        _solve_btn.centerHorizontally(_sidebar);
        _back_to_start_btn.centerHorizontally(_sidebar);
    }

    // Required Core overrides
    void setPosition(const sf::Vector2f &pos) override {
        _bg.setPosition(pos);
    }

    sf::Vector2f getPosition() const override { return _bg.getPosition(); }
    sf::FloatRect getGlobalBounds() const override { return _bg.getGlobalBounds(); }

    ml::RectangleButtonWith<AppManifest> &getBackToStartButton() { return _back_to_start_btn; }

    void onWindowResize(const unsigned int window_x, const unsigned int window_y) override {
        layout({static_cast<float>(window_x), static_cast<float>(window_y)});
    }

private:
    void playNextStep() {
        if (!_playing || _playback_step >= _playback.size()) {
            _playing = false;
            return;
        }

        const Board &next = _playback[_playback_step++];
        const unsigned cols = _puzzle_grid.cols();
        const unsigned to = std::find(next.begin(), next.end(), 0) - next.begin();

        const sf::Vector2u from_cell{_blank_index / cols, _blank_index % cols};
        const sf::Vector2u to_cell{to / cols, to % cols};
        _blank_index = to;

        _puzzle_grid.swapCells(from_cell, to_cell, 0.25f, [this] { playNextStep(); });
    }

    void stopPlayback() {
        _playing = false;
        _playback.clear();
        _playback_step = 0;
    }

    ml::RectangleWith<AppManifest> _bg;
    Header _header;

    PuzzleGrid<PuzzlePiece> _puzzle_grid;

    Sidebar _sidebar;
    ml::RectangleButtonWith<AppManifest> _randomize_btn;
    ml::RectangleButtonWith<AppManifest> _solve_btn;
    ml::RectangleButtonWith<AppManifest> _back_to_start_btn;

    std::vector<Board> _playback;
    std::size_t _playback_step = 0;
    unsigned _blank_index = 0;
    bool _playing = false;
};

#endif //INC_AUTO_SUGGEST_IDLE_SCENE_H
