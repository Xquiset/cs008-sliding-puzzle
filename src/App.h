//
// Created by Sam Leighton on 10/12/26.
//

#ifndef SLIDING_PUZZLE_H
#define SLIDING_PUZZLE_H

#include "AppManifest.h"
#include "Malena/Engine/App/Application.h"
#include "scenes/GameScene.h"
#include "scenes/MenuScene.h"

class App : public ml::ApplicationWith<AppManifest> {
    using Scenes = ml::SceneManager<State>;

public:
    App() : ApplicationWith(
        Resources::get(Ints::ScreenX),
        Resources::get(Ints::ScreenY),
        32,
        Resources::get(Text::AppTitle)
    ) {
        // Apply custom light theme as default
        ml::ThemeManager::apply<AppManifest>(Themes::Light);
    }

    void onInit() override {
        _scenes.bind(State::Idle, _menu_scene);
        _scenes.bind(State::Solving, _game_scene);

        _scenes.attach(*this);
        _scenes.start(State::Idle);

        onResize([this](const unsigned int width, const unsigned int height) {
            _menu_scene.onWindowResize(width, height);
            _game_scene.onWindowResize(width, height);
        });
    }

    void onReady() override {
        _menu_scene.startSimButton().onClick([this] {
            // Empty row input validation
            if (_menu_scene.rowInput().getValue().empty()) {
                _menu_scene.rowInput().setError(true);
                _menu_scene.setErrorMessage("You must supply a row count.");
                return;
            }

            // Empty column validation
            if (_menu_scene.columnInput().getValue().empty()) {
                _menu_scene.columnInput().setError(true);
                _menu_scene.setErrorMessage("You must supply a column count.");
                return;
            }

            // Row and Columns are digits validation
            // Input parsing ignores anything after the first digit
            if (!(std::isdigit(_menu_scene.rowInput().getValue()[0]) && std::isdigit(
                      _menu_scene.columnInput().getValue()[0]))) {
                _menu_scene.rowInput().setError(true);
                _menu_scene.columnInput().setError(true);
                _menu_scene.setErrorMessage("Rows and columns must be numbers.");
                return;
            }

            // Get first input digit from row and col inputs
            const int row = _menu_scene.rowInput().getValue()[0] - '0';
            const int column = _menu_scene.columnInput().getValue()[0] - '0';

            // Row in range validation
            if (row < MIN_ROWS || row > MAX_ROWS) {
                _menu_scene.rowInput().setError(true);
                _menu_scene.setErrorMessage(
                    "Valid row values are between '" + std::to_string(MIN_ROWS) + "' and '" + std::to_string(MAX_ROWS) +
                    "'");
                return;
            }

            // Column in range validation
            if (column < MIN_COLS || column > MAX_COLS) {
                _menu_scene.columnInput().setError(true);
                _menu_scene.setErrorMessage(
                    "Valid column values are between '" + std::to_string(MIN_COLS) + "' and '" +
                    std::to_string(MAX_COLS) + "'");
                return;
            }

            // Clear any pre-existing error messages
            _menu_scene.clearErrorMessage();

            // Rebuild the default game board with the user input dimensions
            _game_scene.setBoardDimensions(row, column);

            // Switch to solving scene
            setState(State::Solving);
        });
        _menu_scene.exitSimButton().onClick([] {
            ml::WindowManager::getWindow().close();
        });

        _game_scene.getBackToStartButton().onClick([this] {
            setState(State::Idle);
        }, false);
    }

private:
    Scenes _scenes;
    GameScene _game_scene;
    MenuScene _menu_scene;

    // FileSystem singleton
    // FileSystem _fs;
};

#endif //SLIDING_PUZZLE_H
