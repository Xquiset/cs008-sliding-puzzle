//
// Created by Sam Leighton on 10/12/26.
//

#pragma once

#ifndef SLIDING_PUZZLE_MANIFEST_H
#define SLIDING_PUZZLE_MANIFEST_H

#include "themes/LightTheme.h"
#include "Malena/Manifests/Manifest.h"

class AppManifest : public ml::Manifest {
public:
    static constexpr auto name = "Manifest";

    static constexpr auto version = "1.0.0";

    static constexpr auto MAX_ROWS = 5;
    static constexpr auto MAX_COLS = 5;
    static constexpr auto MIN_ROWS = 2;
    static constexpr auto MIN_COLS = 2;

    enum class Fonts { Main, Bold, Italic };

    enum class Flag { Selected, Active };

    enum class State { Idle, Solving, Solved };

    enum class Themes { Light };

    enum class Text { AppTitle };

    enum class Ints { ScreenX, ScreenY };

    enum class Booleans { EnableDebug };

private:
    inline static const auto _ = [] {
        // ---- Config ----
        set(Ints::ScreenX, 1920);
        set(Ints::ScreenY, 1080);
        set(Booleans::EnableDebug, false);
        set(Text::AppTitle, std::string("Sliding Puzzle Solver"));

        // ---- Fonts ----
        set(Fonts::Main, "assets/Nunito-Regular.ttf");
        set(Fonts::Bold, "assets/Nunito-Bold.ttf");
        set(Fonts::Italic, "assets/Nunito-Italic.ttf");

        // ---- APPLICATION THEME ----
        set(Themes::Light, LightTheme());

        return 0;
    }();
};

#endif //SLIDING_PUZZLE_MANIFEST_H
