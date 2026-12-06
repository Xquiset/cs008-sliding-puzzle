//
// Created by Sam Leighton on 11/26/26.
//

#pragma once

#ifndef SLIDING_PUZZLE_MENU_SCENE_H
#define SLIDING_PUZZLE_MENU_SCENE_H

#include <Malena/Core/Component.h>
#include <Malena/Traits/Theme/Themeable.h>

#include "../AppManifest.h"
#include "../components/Header.h"

class MenuScene : public ml::ComponentWith<AppManifest>, public ml::Themeable {
public:
    MenuScene() : _header(get(Text::AppTitle)) {
        // Load fonts for all text
        _menu_label.setFont(get(Fonts::Bold));
        _menu_sub_label.setFont(get(Fonts::Main));

        _row_input.setFont(get(Fonts::Main));
        _row_input_label.setFont(get(Fonts::Main));

        _column_input.setFont(get(Fonts::Main));
        _column_input_label.setFont(get(Fonts::Main));

        _error_message.setFont(get(Fonts::Main));
        _error_message.setCharacterSize(ml::ThemeManager::get().fontSize);

        _start_sim_btn.setFont(get(Fonts::Bold));
        _exit_sim_btn.setFont(get(Fonts::Bold));

        _menu_label.setString("Welcome to the automated Sliding Puzzle Solver.");
        _menu_label.setCharacterSize(ml::ThemeManager::get().fontSizeLarge);

        _menu_sub_label.setString(
            "To get started, please enter the dimensions of the puzzle board to solve. (" + std::to_string(MAX_ROWS) +
            " x " + std::to_string(MAX_COLS) + ") is the max.");
        _menu_sub_label.setCharacterSize(ml::ThemeManager::get().fontSize);

        _row_input.setSize({75.f, 66.f});
        _column_input.setSize({75.f, 66.f});

        _row_input_label.setString("(rows)");
        _row_input_label.setCharacterSize(ml::ThemeManager::get().fontSize);
        _row_input.setFontSize(ml::ThemeManager::get().fontSize);

        _column_input_label.setString("(columns)");
        _column_input_label.setCharacterSize(ml::ThemeManager::get().fontSize);
        _column_input.setFontSize(ml::ThemeManager::get().fontSize);

        _start_sim_btn.setString("Start Simulation");
        _start_sim_btn.setCharacterSize(ml::ThemeManager::get().fontSizeLarge);
        _start_sim_btn.setSize({185.f, 65.f});

        _exit_sim_btn.setString("Exit Simulation");
        _exit_sim_btn.setCharacterSize(ml::ThemeManager::get().fontSizeLarge);
        _exit_sim_btn.setSize({185.f, 65.f});

        layout(static_cast<sf::Vector2f>(ml::WindowManager::getWindow().getSize()));

        _header.setPosition(_bg.getPosition());

        _menu_label.setBelow(_header, 25.f);
        _menu_label.centerXInWindow();

        _menu_sub_label.setBelow(_menu_label, 15.f);
        _menu_sub_label.centerXInWindow();

        _row_input.setBelow(_menu_sub_label, 25.f);
        _row_input.centerXInWindow(-50.f);
        _row_input_label.setBelow(_row_input, 10.f);
        _row_input_label.centerHorizontally(_row_input);

        _column_input.setRightOf(_row_input, 25.f);
        _column_input_label.setBelow(_column_input, 10.f);
        _column_input_label.centerHorizontally(_column_input);

        _start_sim_btn.setBelow(_row_input_label, 65.f);
        _start_sim_btn.centerXInWindow(-115.f);

        _error_message.setAbove(_start_sim_btn, 35.f);
        _error_message.centerXInWindow();

        _exit_sim_btn.setRightOf(_start_sim_btn, 45.f);

        _start_sim_btn.onHover([this] {
            _start_sim_btn.setOutlineColor(ml::ThemeManager::get().borderFocus);
        });
        _start_sim_btn.onUnhover([this] {
            _start_sim_btn.setOutlineColor(ml::ThemeManager::get().border);
        });

        _exit_sim_btn.onHover([this] {
            _exit_sim_btn.setOutlineColor(ml::ThemeManager::get().borderFocus);
        });
        _exit_sim_btn.onUnhover([this] {
            _exit_sim_btn.setOutlineColor(ml::ThemeManager::get().border);
        });

        addComponent(_bg);
        addComponent(_header);
        addComponent(_menu_label);
        addComponent(_menu_sub_label);
        addComponent(_row_input);
        addComponent(_row_input_label);
        addComponent(_column_input);
        addComponent(_column_input_label);
        addComponent(_start_sim_btn);
        addComponent(_exit_sim_btn);
        addComponent(_error_message);

        MenuScene::onThemeApplied(ml::ThemeManager::get());
    }

    void layout(sf::Vector2f size) {
        _bg.setSize(size);
        _header.setSize({size.x, 66.f});
    }

    ml::RectangleButtonWith<AppManifest> &startSimButton() {
        return _start_sim_btn;
    }

    ml::RectangleButtonWith<AppManifest> &exitSimButton() {
        return _exit_sim_btn;
    }

    ml::TextInputWith<AppManifest> &rowInput() {
        return _row_input;
    }

    ml::TextInputWith<AppManifest> &columnInput() {
        return _column_input;
    }

    void onThemeApplied(const ml::Theme &theme) override {
        if (isThemeLocked()) return;

        _bg.setFillColor(theme.background);

        _menu_label.setFillColor(theme.onSurface);
        _menu_sub_label.setFillColor(theme.onSurface);

        _row_input_label.setFillColor(theme.onSurface);
        _column_input_label.setFillColor(theme.onSurface);

        _start_sim_btn.setFillColor(theme.onPrimary);
        _start_sim_btn.setRadius(theme.radius);
        _start_sim_btn.setOutlineColor(theme.border);;
        _start_sim_btn.setOutlineThickness(theme.borderThickness);

        _exit_sim_btn.setFillColor(theme.onPrimary);
        _exit_sim_btn.setRadius(theme.radius);
        _exit_sim_btn.setOutlineColor(theme.border);;
        _exit_sim_btn.setOutlineThickness(theme.borderThickness);

        _error_message.setFillColor(theme.error);
    }

    void setErrorMessage(const std::string &message) {
        _error_message.setString(message);
        _error_message.centerXInWindow();
    }

    void clearErrorMessage() {
        _error_message.setString("");
        _error_message.centerXInWindow();
    }

    // Required Core overrides
    void setPosition(const sf::Vector2f &pos) override {
        _bg.setPosition(pos);
    }

    sf::Vector2f getPosition() const override { return _bg.getPosition(); }
    sf::FloatRect getGlobalBounds() const override { return _bg.getGlobalBounds(); }

    void onWindowResize(const unsigned int window_x, const unsigned int window_y) override {
        layout({static_cast<float>(window_x), static_cast<float>(window_y)});
    }

private:
    ml::RectangleWith<AppManifest> _bg;

    ml::TextInputWith<AppManifest> _row_input;
    ml::Text _row_input_label;

    ml::TextInputWith<AppManifest> _column_input;
    ml::Text _column_input_label;

    Header _header;

    ml::Text _menu_label;
    ml::Text _menu_sub_label;
    ml::Text _error_message;

    ml::RectangleButtonWith<AppManifest> _start_sim_btn;
    ml::RectangleButtonWith<AppManifest> _exit_sim_btn;
};

#endif //SLIDING_PUZZLE_MENU_SCENE_H
